#include <Input/ActionMapper.h>
#include <Core/Input.h>

namespace KBT {
	void ActionMapper::Bind(SDL_Scancode key, ActionID id)
	{
		if (key < 0 || key >= SDL_SCANCODE_COUNT) return;
		if (!m_names.contains(id)) {
			KBT_WARN("Binding to an undeclared action: " + std::to_string(static_cast<uint32_t>(id)));
		}

		auto& list = m_byKey[key];
		if (std::find(list.begin(), list.end(), id) == list.end()) {
			list.push_back(id);
		}
	}

	void ActionMapper::Unbind(SDL_Scancode key, ActionID id)
	{
		if (key < 0 || key >= SDL_SCANCODE_COUNT) return;
		std::erase(m_byKey[key], id);
	}

	void ActionMapper::Update(const InputManager& input, float dt)
	{
		for (Pending& p : m_pending) {
			p.action.stillHeld = p.key != SDL_SCANCODE_UNKNOWN && input.IsKeyHeld(p.key);
			if (p.action.stillHeld) {
				p.action.heldTime += dt;
			} else {
				p.sinceRelease += dt;
			}
		}

		std::erase_if(m_pending, [this](const Pending& p) {
			return !p.action.stillHeld && p.sinceRelease > m_bufferWindow;
			});

		for (SDL_Scancode k : input.Keys().pressed) {
			for (ActionID a : m_byKey[k]) {
				m_pending.push_back({ { a, true, 0.f }, k, 0.f });
			}
		}
	}

	void ActionMapper::Consume(const std::function<bool(const ConsumedAction&)>& tryConsume)
	{
		std::erase_if(m_pending, [&](const Pending& p) { return tryConsume(p.action);});
	}

	ActionID ActionMapper::Declare(std::string_view name)
	{
		ActionID id = MakeAction(name);
		auto [it, inserted] = m_names.try_emplace(id, name);
		if (!inserted && it->second != name) {
			KBT_ERROR("Action id collision: '" + std::string(name) + "' and '" + it->second + "'");
		}
		return id;
	}

	std::string_view ActionMapper::NameOf(ActionID id) const
	{
		auto it = m_names.find(id);
		return it != m_names.end() ? std::string_view(it->second) : std::string_view("<undeclared>");
	}
}