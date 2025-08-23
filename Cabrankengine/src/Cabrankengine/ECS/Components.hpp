#pragma once

#include <string>
#include <Cabrankengine/Renderer/OrthographicCamera.h>
#include <glm/glm.hpp>
#include <imgui.h>

namespace cabrankengine
{
	// TODO: Convert this to a struct without a base. Check the "has" inside EntityManager.
	// TODO: How to make this extensible by the user?
	class Component
	{
	public:
		bool has = false;
	};

	class CPlayer : public Component {};
	class CEnemy : public Component {};
	class CBullet : public Component {};

	class CCamera : public Component
	{
	public:

		CCamera() : camera(0.f, 0.f, 0.f, 0.f) {}

		// x and y will be the camera clipping plane horizontal and vertical sizes respectively
		CCamera(float x, float y) : camera(-x / 2.f, x / 2.f, y / 2.f, -y / 2.f) {}

		cabrankengine::OrthographicCamera camera;
	};

	class CTransform : public Component
	{
	public:
		glm::vec3 position;
		glm::vec3 rotation;
		glm::vec3 scale;

		CTransform() : position(0.f), rotation(0.f), scale(1.f) {}

		CTransform(const glm::vec3& p, const glm::vec3& r, const glm::vec3& s)
			: position(p), rotation(r), scale(s) {}
	};

	class CCollisionBox : public Component
	{
	public:
		glm::vec3 size;
		glm::vec3 halfSize;

		CCollisionBox() : size(1.f), halfSize(0.5f) {}

		CCollisionBox(const glm::vec3& s)
			: size(s), halfSize(s.x / 2.f, s.y / 2.f, s.z / 2.f) {}
	};

	class CLinearVelocity : public Component
	{
	public:
		glm::vec3 direction;
		float speed;

		CLinearVelocity() : direction(0.f), speed(0.f) {}
		CLinearVelocity(const glm::vec3& dir, float s) : direction(dir), speed(s) {}
	};

	class CMouseAim : public Component {
	public:
		glm::vec2 aimPosition; // Position where the mouse is aiming

		CMouseAim() : aimPosition(0.f) {}
		CMouseAim(const glm::vec2& aimPos) : aimPosition(aimPos) {}
	};

	class CColor : public Component {
	public:
		glm::vec4 RGBA;
		
		CColor() : RGBA(1.f) {}
		CColor(const glm::vec4& c) : RGBA(c) {}
	};

	class CText : public Component {
		public:
			ImFont* font; // Using ImFont as a placeholder for texture representation
			float size;
			glm::vec2 position; // 2D position for text rendering
			glm::u8vec4 color; // RGBA color for the text

			CText() : font(nullptr), size(12.f), position(0.f), color(255) {}
			CText(ImFont* f, float s, const glm::vec2& pos, const glm::u8vec4& col)
				: font(f), size(s), position(pos), color(col) {
			}
	};

	class CScore : public Component {
		public:
			int value;

			CScore() : value(0) {}
			CScore(int v) : value(v) {}
	};

	class CAudio2D : public Component {
		public:
			std::string_view filePath;
			bool looped;

			CAudio2D() : filePath(), looped(false) {}
			CAudio2D(std::string_view f, bool l = false) : filePath(f), looped(l) {}
	};
}
