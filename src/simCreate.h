#pragma once

/**
 * @file
 * @brief Creators that write sim PODs. No engine types.
 */

#include <glm/glm.hpp>
#include <string>
#include "ecs/MEcs.h"
#include "CDrawStyle.h"
#include "CMesh.h"
#include "CParticleEmitter.h"
#include "CSimCloth.h"

namespace rig {
namespace sim {

inline rigkit::ecs::CDrawStyle clothFill() {
	rigkit::ecs::CDrawStyle s;
	s.setFillColor(0.35f, 0.72f, 0.85f);
	s.hasStroke = false;
	return s;
}

inline rigkit::ecs::CDrawStyle planeFill() {
	rigkit::ecs::CDrawStyle s;
	s.setFillColor(0.28f, 0.28f, 0.32f);
	s.hasStroke = false;
	return s;
}

inline rigkit::ecs::CDrawStyle sphereFill() {
	rigkit::ecs::CDrawStyle s;
	s.setFillColor(0.95f, 0.45f, 0.18f);
	s.hasStroke = false;
	return s;
}

/**
 * @brief Scene gravity entity (`CSimWorld`).
 */
entt::entity makeWorld(rigkit::MEcs& ecs, glm::vec3 gravity = {0.f, -9.81f, 0.f}, int substeps = 8,
					   const std::string& name = {});
entt::entity makeWorld(glm::vec3 gravity = {0.f, -9.81f, 0.f}, int substeps = 8,
					   const std::string& name = {});

/**
 * @brief Wind acceleration entity (`CSimWind`).
 */
entt::entity makeWind(rigkit::MEcs& ecs, glm::vec3 direction = {1.f, 0.f, 0.f},
					  float strength = 2.f, const std::string& name = {});
entt::entity makeWind(glm::vec3 direction = {1.f, 0.f, 0.f}, float strength = 2.f,
					  const std::string& name = {});

/**
 * @brief Static plane plus a draw quad (`CSimPlane` + `CMesh`).
 */
entt::entity makePlane(rigkit::MEcs& ecs, glm::vec3 normal = {0.f, 1.f, 0.f}, float offset = 0.f,
					   const rigkit::ecs::CDrawStyle& style = planeFill(),
					   const std::string& name = {});
entt::entity makePlane(glm::vec3 normal = {0.f, 1.f, 0.f}, float offset = 0.f,
					   const rigkit::ecs::CDrawStyle& style = planeFill(),
					   const std::string& name = {});

/**
 * @brief Cloth recipe + rest-pose `CMesh` on one entity.
 */
entt::entity makeCloth(rigkit::MEcs& ecs, int cols = 24, int rows = 16, float spacing = 0.25f,
					   glm::vec3 origin = {0.f, 4.f, 0.f},
					   rigkit::ecs::CSimCloth::Pin pin = rigkit::ecs::CSimCloth::Pin::TopCorners,
					   const rigkit::ecs::CDrawStyle& style = clothFill(),
					   const std::string& name = {});
entt::entity makeCloth(int cols = 24, int rows = 16, float spacing = 0.25f,
					   glm::vec3 origin = {0.f, 4.f, 0.f},
					   rigkit::ecs::CSimCloth::Pin pin = rigkit::ecs::CSimCloth::Pin::TopCorners,
					   const rigkit::ecs::CDrawStyle& style = clothFill(),
					   const std::string& name = {});

/**
 * @brief Dynamic sphere: `CRigidbody` + `CSimShape` + drawn `CSphere`.
 */
entt::entity makeSphere(rigkit::MEcs& ecs, glm::vec3 position, float radius = 0.4f,
						float mass = 1.f, glm::vec3 velocity = {0.f, 0.f, 0.f},
						const rigkit::ecs::CDrawStyle& style = sphereFill(),
						const std::string& name = {});
entt::entity makeSphere(glm::vec3 position, float radius = 0.4f, float mass = 1.f,
						glm::vec3 velocity = {0.f, 0.f, 0.f},
						const rigkit::ecs::CDrawStyle& style = sphereFill(),
						const std::string& name = {});

/**
 * @brief Particle emitter entity (`CTransform` + `CParticleEmitter` + `CRenderBlend`).
 * @details Speaks `rig.sim.particle_emitter`. Step and GPU present live in **rigParticles**.
 */
entt::entity makeParticleEmitter(rigkit::MEcs& ecs, glm::vec3 position = {0.f, 0.f, 0.f},
								 float rate = 40.f, float lifetime = 2.0f, int maxParticles = 1000,
								 const std::string& name = {});
entt::entity makeParticleEmitter(glm::vec3 position = {0.f, 0.f, 0.f}, float rate = 40.f,
								 float lifetime = 2.0f, int maxParticles = 1000,
								 const std::string& name = {});

/**
 * @brief Fill `CMesh` positions and triangle indices from a cloth recipe.
 * @details Vertices are local to `cloth.origin`. Call after editing cols/rows.
 */
void fillClothMesh(const rigkit::ecs::CSimCloth& cloth, rigkit::ecs::CMesh& mesh);

} // namespace sim
} // namespace rig
