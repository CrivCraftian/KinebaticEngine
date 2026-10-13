#pragma once

namespace KBT {
	struct float2 {
		float x = 0.f;
		float y = 0.f;

		float MagSqaured() const {
			return x * x + y * y;
		};

		float Magnitude() const {
			return std::sqrt(MagSqaured());
		};


		float Dot(float2& v) const {
			return x * v.x + y * v.y;
		}

		float2 Normalized() const {
			const float length = Magnitude();
			if (length == 0.f) return {};
			return *this / length;

		}

		float2 Perpendicular() const {
			return { -y, x };
		}

		float DistanceTo(const float2& v) const {
			return (*this - v).Magnitude();
		}

		float2 operator*(float scalar) const {
			return { x * scalar, y * scalar };
		}

		float2 operator/(float scalar) const {
			return { x / scalar, y / scalar };
		}

		float2 operator+(float scalar) const {
			return { x + scalar, y + scalar };
		}

		float2 operator-(float scalar) const {
			return { x - scalar, y - scalar };
		}

		float2 operator-() const {
			return { -x, -y };
		}

		float2 operator+(const float2& v) const {
			return { x + v.x, y + v.y };
		}

		float2 operator-(const float2& v) const {
			return { x - v.x, y - v.y };
		}

		float2 operator*(const float2& v) const {
			return { x * v.x, y * v.y };
		}

		float2& operator+=(const float2& v) {
			x += v.x; y += v.y;
			return *this;
		}

		float2& operator-=(const float2& v) {
			x -= v.x; y -= v.y;
			return *this;
		}

		float2& operator*=(const float2& v) {
			x *= v.x; y *= v.y;
			return *this;
		}

		bool operator==(const float2& v) const {
			return x == v.x && y == v.y;
		}

		bool operator!=(const float2& v) const {
			return !(*this == v);
		}

		operator int2() const {
			return {
				static_cast<int>(x),
				static_cast<int>(y)
			};
		}


#ifdef KBT_RENDERER_D3D11
#include <DirectXMath.h>

		operator DirectX::XMFLOAT2() const {
			return { x, y };
		}
#endif
	};

	struct float3 {
		float x = 0.f;
		float y = 0.f;
		float z = 0.f;

		const float MagSquared() {
			return x * x + y * y + z * z;
		}

		const float Magnitude() {
			return std::sqrt(x * x + y * y + z * z);
		};

		float MagSqaured() const {
			return x * x + y * y + z * z;
		}

		float Magnitude() const {
			return std::sqrt(MagSqaured());
		}

		float Dot(const float3& v) const {
			return x * v.x + y * v.y + z * v.z;
		}

		float3 Cross(const float3& v) const {
			return {
				y * v.z - z * v.y,
				z * v.x - x * v.z,
				x * v.y - y * v.x
			};
		}

		float3 Normalized() const {
			const float length = Magnitude();
			if (length == 0.f) return {};
			return *this / length;
		}

		float DistanceTo(const float3& v) const {
			return (*this - v).Magnitude();
		}

		float3 operator*(float scalar) const {
			return { x * scalar, y * scalar, z * scalar };
		}

		float3 operator/(float scalar) const {
			return { x / scalar, y / scalar, z / scalar };
		}

		float3 operator+(float scalar) const {
			return { x + scalar, y + scalar, z + scalar };
		}

		float3 operator-(float scalar) const {
			return { x - scalar, y - scalar, z - scalar };
		}

		float3 operator-() const {
			return { -x, -y, -z };
		}

		float3 operator+(const float3& v) const {
			return { x + v.x, y + v.y, z + v.z };
		}

		float3 operator-(const float3& v) const {
			return { x - v.x, y - v.y, z - v.z };
		}

		float3 operator*(const float3& v) const {
			return { x * v.x, y * v.y, z * v.z };
		}

		float3& operator+=(const float3& v) {
			x += v.x; y += v.y; z += v.z;
			return *this;
		}

		float3& operator-=(const float3& v) {
			x -= v.x; y -= v.y; z -= v.z;
			return *this;
		}

		float3& operator*=(const float3& v) {
			x *= v.x; y *= v.y; z *= v.z;
			return *this;
		}

		bool operator==(const float3& v) const {
			return x == v.x && y == v.y && z == v.z;
		}

		bool operator!=(const float3& v) const {
			return !(*this == v);
		}

		operator int3() const {
			return {
				static_cast<int>(x),
				static_cast<int>(y),
				static_cast<int>(z)
			};
		}

#ifdef KBT_RENDERER_D3D11
#include <DirectXMath.h>

		operator DirectX::XMFLOAT3() const {
			return { x, y, z };
		}
#endif
	};

	struct float4 {
		float x = 0.f;
		float y = 0.f;
		float z = 0.f;
		float w = 0.f;

		float MagSquared() {
			return x * x + y * y + z * z + w * w;
		};

		float Magnitude() {
			return std::sqrt(x * x + y * y + z * z + w * w);
		};

		float MagSqaured() const {
			return x * x + y * y + z * z + w * w;
		}

		float Magnitude() const {
			return std::sqrt(MagSqaured());
		}

		float Dot(const float4& v) const {
			return x * v.x + y * v.y + z * v.z + w * v.w;
		}

		float4 Normalized() const {
			const float length = Magnitude();
			if (length == 0.f) return {};
			return *this / length;
		}

		float DistanceTo(const float4& v) const {
			return (*this - v).Magnitude();
		}

		float4 operator*(float scalar) const {
			return { x * scalar, y * scalar, z * scalar, w * scalar };
		}

		float4 operator/(float scalar) const {
			return { x / scalar, y / scalar, z / scalar, w / scalar };
		}

		float4 operator+(float scalar) const {
			return { x + scalar, y + scalar, z + scalar, w + scalar };
		}

		float4 operator-(float scalar) const {
			return { x - scalar, y - scalar, z - scalar, w - scalar };
		}

		float4 operator-() const {
			return { -x, -y, -z, -w };
		}

		float4 operator+(const float4& v) const {
			return { x + v.x, y + v.y, z + v.z, w + v.w };
		}

		float4 operator-(const float4& v) const {
			return { x - v.x, y - v.y, z - v.z, w - v.w };
		}

		float4 operator*(const float4& v) const {
			return { x * v.x, y * v.y, z * v.z, w * v.w };
		}

		float4& operator+=(const float4& v) {
			x += v.x; y += v.y; z += v.z; w += v.w;
			return *this;
		}

		float4& operator-=(const float4& v) {
			x -= v.x; y -= v.y; z -= v.z; w -= v.w;
			return *this;
		}

		float4& operator*=(const float4& v) {
			x *= v.x; y *= v.y; z *= v.z; w *= v.w;
			return *this;
		}

		bool operator==(const float4& v) const {
			return x == v.x && y == v.y && z == v.z && w == v.w;
		}

		bool operator!=(const float4& v) const {
			return !(*this == v);
		}

		operator int4() const {
			return {
				static_cast<int>(x),
				static_cast<int>(y),
				static_cast<int>(z),
				static_cast<int>(w)
			};
		}

#ifdef KBT_RENDERER_D3D11
#include <DirectXMath.h>

		operator DirectX::XMFLOAT4() const {
			return { x, y, z, w };
		}
#endif
	};

	struct int2 {
		int x = 0;
		int y = 0;

		int MagSquared() const {
			return x * x + y * y;
		}

		float Magnitude() const {
			return std::sqrt(static_cast<float>(MagSquared()));
		}

		int Dot(const int2& v) const {
			return x * v.x + y * v.y;
		}

		int2 Normalized() const {
			const float length = Magnitude();
			if (length == 0.f) return {};
			return {
				static_cast<int>(x / length),
				static_cast<int>(y / length)
			};
		}

		int2 Perpendicular() const {
			return { -y, x };
		}

		float DistanceTo(const int2& v) const {
			const int2 difference = *this - v;
			return difference.Magnitude();
		}

		int2 operator*(int scalar) const {
			return { x * scalar, y * scalar };
		}

		int2 operator/(int scalar) const {
			return { x / scalar, y / scalar };
		}

		int2 operator+(int scalar) const {
			return { x + scalar, y + scalar };
		}

		int2 operator-(int scalar) const {
			return { x - scalar, y - scalar };
		}

		int2 operator-() const {
			return { -x, -y };
		}

		int2 operator+(const int2& v) const {
			return { x + v.x, y + v.y };
		}

		int2 operator-(const int2& v) const {
			return { x - v.x, y - v.y };
		}

		int2 operator*(const int2& v) const {
			return { x * v.x, y * v.y };
		}

		int2& operator+=(const int2& v) {
			x += v.x;
			y += v.y;
			return *this;
		}

		int2& operator-=(const int2& v) {
			x -= v.x;
			y -= v.y;
			return *this;
		}

		int2& operator*=(const int2& v) {
			x *= v.x;
			y *= v.y;
			return *this;
		}

		bool operator==(const int2& v) const {
			return x == v.x && y == v.y;
		}

		bool operator!=(const int2& v) const {
			return !(*this == v);
		}

		operator float2() const {
			return {
				static_cast<float>(x),
				static_cast<float>(y)
			};
		}
	};

	struct int3 {
		int x = 0;
		int y = 0;
		int z = 0;

		int MagSquared() const {
			return x * x + y * y + z * z;
		}

		float Magnitude() const {
			return std::sqrt(static_cast<float>(MagSquared()));
		}

		int Dot(const int3& v) const {
			return x * v.x + y * v.y + z * v.z;
		}

		int3 Cross(const int3& v) const {
			return {
				y * v.z - z * v.y,
				z * v.x - x * v.z,
				x * v.y - y * v.x
			};
		}

		float3 Normalized() const {
			const float length = Magnitude();
			if (length == 0.f) return {};
			return {
				static_cast<float>(x) / length,
				static_cast<float>(y) / length,
				static_cast<float>(z) / length
			};
		}

		float DistanceTo(const int3& v) const {
			return (*this - v).Magnitude();
		}

		int3 operator*(int scalar) const {
			return { x * scalar, y * scalar, z * scalar };
		}

		int3 operator/(int scalar) const {
			return { x / scalar, y / scalar, z / scalar };
		}

		int3 operator+(int scalar) const {
			return { x + scalar, y + scalar, z + scalar };
		}

		int3 operator-(int scalar) const {
			return { x - scalar, y - scalar, z - scalar };
		}

		int3 operator-() const {
			return { -x, -y, -z };
		}

		int3 operator+(const int3& v) const {
			return { x + v.x, y + v.y, z + v.z };
		}

		int3 operator-(const int3& v) const {
			return { x - v.x, y - v.y, z - v.z };
		}

		int3 operator*(const int3& v) const {
			return { x * v.x, y * v.y, z * v.z };
		}

		int3& operator+=(const int3& v) {
			x += v.x;
			y += v.y;
			z += v.z;
			return *this;
		}

		int3& operator-=(const int3& v) {
			x -= v.x;
			y -= v.y;
			z -= v.z;
			return *this;
		}

		int3& operator*=(const int3& v) {
			x *= v.x;
			y *= v.y;
			z *= v.z;
			return *this;
		}

		bool operator==(const int3& v) const {
			return x == v.x && y == v.y && z == v.z;
		}

		bool operator!=(const int3& v) const {
			return !(*this == v);
		}

		operator float3() const {
			return {
				static_cast<float>(x),
				static_cast<float>(y),
				static_cast<float>(z)
			};
		}
	};


	struct int4 {
		int x = 0;
		int y = 0;
		int z = 0;
		int w = 0;

		int MagSquared() const {
			return x * x + y * y + z * z + w * w;
		}

		float Magnitude() const {
			return std::sqrt(static_cast<float>(MagSquared()));
		}

		int Dot(const int4& v) const {
			return x * v.x + y * v.y + z * v.z + w * v.w;
		}

		float4 Normalized() const {
			const float length = Magnitude();
			if (length == 0.f) return {};
			return {
				static_cast<float>(x) / length,
				static_cast<float>(y) / length,
				static_cast<float>(z) / length,
				static_cast<float>(w) / length
			};
		}

		float DistanceTo(const int4& v) const {
			return (*this - v).Magnitude();
		}

		int4 operator*(int scalar) const {
			return { x * scalar, y * scalar, z * scalar, w * scalar };
		}

		int4 operator/(int scalar) const {
			return { x / scalar, y / scalar, z / scalar, w / scalar };
		}

		int4 operator+(int scalar) const {
			return { x + scalar, y + scalar, z + scalar, w + scalar };
		}

		int4 operator-(int scalar) const {
			return { x - scalar, y - scalar, z - scalar, w - scalar };
		}

		int4 operator-() const {
			return { -x, -y, -z, -w };
		}

		int4 operator+(const int4& v) const {
			return { x + v.x, y + v.y, z + v.z, w + v.w };
		}

		int4 operator-(const int4& v) const {
			return { x - v.x, y - v.y, z - v.z, w - v.w };
		}

		int4 operator*(const int4& v) const {
			return { x * v.x, y * v.y, z * v.z, w * v.w };
		}

		int4& operator+=(const int4& v) {
			x += v.x;
			y += v.y;
			z += v.z;
			w += v.w;
			return *this;
		}

		int4& operator-=(const int4& v) {
			x -= v.x;
			y -= v.y;
			z -= v.z;
			w -= v.w;
			return *this;
		}

		int4& operator*=(const int4& v) {
			x *= v.x;
			y *= v.y;
			z *= v.z;
			w *= v.w;
			return *this;
		}

		bool operator==(const int4& v) const {
			return x == v.x && y == v.y && z == v.z && w == v.w;
		}

		bool operator!=(const int4& v) const {
			return !(*this == v);
		}

		operator float4() const {
			return {
				static_cast<float>(x),
				static_cast<float>(y),
				static_cast<float>(z),
				static_cast<float>(w)
			};
		}
	};
}