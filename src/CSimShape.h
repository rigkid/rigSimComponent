#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Collision shape beside `CRigidbody`. Speaks `x.rigkit.sim.shape`.
 * @details Mass stays on `CRigidbody`. `Box` is reserved and not built yet.
 */
struct CSimShape {
	enum class Kind : int { Sphere = 0, Box = 1 };

	Kind kind = Kind::Sphere;
	float radius = 0.4f;
	glm::vec3 halfExtents{0.5f, 0.5f, 0.5f};
	float friction = 0.3f;
	float restitution = 0.4f;

	std::vector<sProp> GetProperties() {
		static constexpr const char* kKindNames[] = {"Sphere", "Box"};
		return {{0, "Kind", EPT_ENUM, reinterpret_cast<int*>(&kind), kKindNames, 2},
				{1, "Radius", EPT_FLOAT, &radius},
				{2, "Half extents", EPT_VEC3, &halfExtents},
				{3, "Friction", EPT_FLOAT, &friction},
				{4, "Restitution", EPT_FLOAT, &restitution}};
	}
};

} // namespace ecs
} // namespace rigkit
