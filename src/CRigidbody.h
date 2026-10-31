#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Point-mass launch constants. Speaks `rig.sim.rigidbody`.
 * @details Authored initial conditions. Pose lives on `CTransform` and is
 * written as the sim runs. `velocity` stays the launch velocity - the solver
 * does not write the live speed back. `hasGravity` false means use the scene
 * ambient gravity from `CSimWorld`.
 */
struct CRigidbody {
	glm::vec3 velocity{0.f, 0.f, 0.f};
	float mass = 1.f;
	float drag = 0.f;
	glm::vec3 gravity{0.f, 0.f, 0.f};
	bool hasGravity = false;

	std::vector<sProp> GetProperties() {
		return {{0, "Velocity", EPT_VEC3, &velocity},
				{1, "Mass", EPT_FLOAT, &mass},
				{2, "Drag", EPT_FLOAT, &drag},
				{3, "Gravity override", EPT_BOOL, &hasGravity},
				{4, "Gravity", EPT_VEC3, &gravity}};
	}
};

} // namespace ecs
} // namespace rigkit
