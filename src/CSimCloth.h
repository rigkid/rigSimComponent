#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Cloth grid recipe. Speaks `x.rigkit.sim.cloth`.
 * @details Particles live inside the engine. The same entity carries `CMesh`
 * for drawing. Mesh vertices are live state, not the saved recipe. Pin row 0
 * is the origin row (top when `down` points toward -Y).
 */
struct CSimCloth {
	enum class Pin : int { None = 0, TopRow = 1, TopCorners = 2 };

	int cols = 24;
	int rows = 16;
	float spacing = 0.25f;
	glm::vec3 origin{0.f, 4.f, 0.f};
	glm::vec3 right{1.f, 0.f, 0.f};
	glm::vec3 down{0.f, -1.f, 0.f};
	Pin pin = Pin::TopCorners;
	float invMass = 1.f;
	float structuralCompliance = 0.f;
	float shearCompliance = 1e-6f;
	float bendCompliance = 1e-3f;

	std::vector<sProp> GetProperties() {
		static constexpr const char* kPinNames[] = {"None", "Top Row", "Top Corners"};
		return {{0, "Cols", EPT_INT, &cols},
				{1, "Rows", EPT_INT, &rows},
				{2, "Spacing", EPT_FLOAT, &spacing},
				{3, "Origin", EPT_VEC3, &origin},
				{4, "Right", EPT_VEC3, &right},
				{5, "Down", EPT_VEC3, &down},
				{6, "Pin", EPT_ENUM, reinterpret_cast<int*>(&pin), kPinNames, 3},
				{7, "Inv mass", EPT_FLOAT, &invMass},
				{8, "Structural compliance", EPT_FLOAT, &structuralCompliance},
				{9, "Shear compliance", EPT_FLOAT, &shearCompliance},
				{10, "Bend compliance", EPT_FLOAT, &bendCompliance}};
	}
};

} // namespace ecs
} // namespace rigkit
