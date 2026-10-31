#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Scene gravity and substep count. Speaks `x.rigkit.sim.world`.
 * @details One entity per scene. Per-body gravity stays on `CRigidbody`.
 */
struct CSimWorld {
	glm::vec3 gravity{0.f, -9.81f, 0.f};
	int substeps = 8;

	std::vector<sProp> GetProperties() {
		return {{0, "Gravity", EPT_VEC3, &gravity}, {1, "Substeps", EPT_INT, &substeps}};
	}
};

} // namespace ecs
} // namespace rigkit
