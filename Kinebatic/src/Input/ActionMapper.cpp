#include <Input/ActionMapper.h>
#include <Core/Input.h>

namespace KBT {
	void ActionMapper::Bind(SDL_Scancode key, ActionID id, InputType type)
	{
		if (key < 0 || key >= SDL_SCANCODE_COUNT) return;
		if (!m_names.contains(id)) {
			KBT_WARN("Binding to an undeclared action: " + std::to_string(static_cast<uint32_t>(id)));
		}

		auto& list = m_byKey[key];

		auto it = std::find_if(list.begin(), list.end(),
			[&](const Binding& b)
			{
				return b.id == id && b.type == type;
			});

		if (it == list.end())
			list.push_back({ id, type });
	}

	void ActionMapper::Bind(MouseButton button, ActionID id, InputType type)
	{
		if (!m_names.contains(id)) {
			KBT_WARN("Binding to an undeclared action: " + std::to_string(static_cast<uint32_t>(id)));
		}

		auto& list = m_byMouse[static_cast<int>(button)];

		auto it = std::find_if(list.begin(), list.end(),
			[&](const Binding& b) {
				return b.id == id && b.type == type;
			});

		if (it == list.end())
			list.push_back({ id, type });
	}

	void ActionMapper::BindAxis(ActionID id, SDL_Scancode key, glm::vec2 contribution)
	{
		if (key < 0 || key >= SDL_SCANCODE_COUNT) return;
		AddAxisBinding({ id, AxisBinding::Source::Key, static_cast<int>(key), contribution });
	}

	void ActionMapper::BindAxis(ActionID id, MouseAxis source, glm::vec2 scale)
	{
		const auto s = (source == MouseAxis::Move) ? AxisBinding::Source::MouseMove : AxisBinding::Source::Wheel;
		AddAxisBinding({ id, s, 0, scale });
	}

	void ActionMapper::Unbind(SDL_Scancode key, ActionID id)
	{
		if (key < 0 || key >= SDL_SCANCODE_COUNT) return;
		std::erase_if(m_byKey[key], [id](const Binding& b)
			{
				return b.id == id;
			});
	}

	void ActionMapper::Update(const InputManager& input, float dt)
	{
		for (Pending& p : m_pending) {
			p.action.stillHeld = IsDown(input, p.source);
			if (p.action.stillHeld) {
				p.action.heldTime += dt;
			} else {
				p.sinceRelease += dt;
			}
		}

		std::erase_if(m_pending, [this](const Pending& p) {
			return !p.action.stillHeld && p.sinceRelease > m_bufferWindow;
			});

		for (int b = SDL_BUTTON_LEFT; b <= SDL_BUTTON_X2; ++b) {
			if (input.MousePressed(b)) {
				for (const auto& bind : m_byMouse[b]) {
					if (bind.type == InputType::Press ||
						bind.type == InputType::Held ||
						bind.type == InputType::Release) {

						m_pending.push_back({
							{ bind.id, bind.type, true, 0.f },
							{ InputSource::Type::Mouse, b },
							0.f
							});
					}
				}
			}

			if (input.MouseReleased(b)) {
				for (auto& p : m_pending) {
					if (p.source.Type != InputSource::Type::Mouse ||
						p.source.code != b ||
						p.action.inputType == InputType::Press)
						continue;

					p.action.stillHeld = false;
					p.sinceRelease = 0.f;
				}
			}
		}


		for (SDL_Scancode key : input.Keys().pressed)
		{
			if (key < 0 || key >= SDL_SCANCODE_COUNT)
				continue;

			for (const Binding& b : m_byKey[key]) {
				m_pending.push_back({
					{ b.id, b.type, true, 0.f },
					{ InputSource::Type::Key, key },
					0.f
					});
			}
		}

		for (SDL_Scancode key : input.Keys().released)
		{
			if (key < 0 || key >= SDL_SCANCODE_COUNT)
				continue;

			for (auto& p : m_pending) {
				if (p.source.Type != InputSource::Type::Key ||
					p.source.code != key ||
					p.action.inputType == InputType::Press)
					continue;

				p.action.stillHeld = false;
				p.sinceRelease = 0.f;
			}
		}

		for (auto& [id, s] : m_axisState) s = {};

		for (const AxisBinding& b : m_axisBindings) {
			AxisState& s = m_axisState[b.id];
			switch (b.source) {
				case AxisBinding::Source::Key:
					if (input.IsKeyHeld(static_cast<SDL_Scancode>(b.code))) s.keys += b.amount; break;
				case AxisBinding::Source::MouseMove: 
					s.mouse += input.MouseDelta() * b.amount; break;
				case AxisBinding::Source::Wheel:
					s.mouse += glm::vec2(0.f, input.Wheel()) * b.amount; break;
			}
		}
	}

	void ActionMapper::Consume(const std::function<bool(const ConsumedAction&)>& tryConsume)
	{
		std::erase_if(m_pending, [&](const Pending& p) { 
			if (p.action.inputType == InputType::Release &&
				p.action.stillHeld)
				return false;

			if (!tryConsume(p.action)) return false;

			if (p.action.inputType == InputType::Held && p.action.stillHeld) return false;

			return true;
			});
	}

	bool ActionMapper::IsAxis(const ActionID id) const
	{
		return m_axisState.contains(id);
	}

	glm::vec2 ActionMapper::Value(ActionID id) const
	{
		auto it = m_axisState.find(id);
		return it != m_axisState.end() ? it->second.Value() : glm::vec2(0.f);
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

	bool ActionMapper::IsDown(const InputManager& in, const InputSource& s) const
	{
		switch (s.Type) {
		case InputSource::Type::Key:
			return in.IsKeyHeld(static_cast<SDL_Scancode>(s.code));
		case InputSource::Type::Mouse:
			return in.MouseHeld(s.code);
		default:
			return false;
		}
	}

	void ActionMapper::AddAxisBinding(const AxisBinding& b)
	{
		if (!m_names.contains(b.id)) {
			KBT_WARN("Binding to an undeclared action: " + std::to_string(static_cast<uint32_t>(b.id)));
		}

		auto it = std::find_if(m_axisBindings.begin(), m_axisBindings.end(), [&](const AxisBinding& axis) {
			return axis.id == b.id && axis.source == b.source && axis.code == b.code;
			});

		if (it != m_axisBindings.end()) it->amount = b.amount;
		else m_axisBindings.push_back(b);

		m_axisState.try_emplace(b.id);
	}
}