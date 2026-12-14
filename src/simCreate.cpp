#include "simCreate.h"

#include "CMesh.h"
#include "CParticleEmitter.h"
#include "CRenderBlend.h"
#include "CRigidbody.h"
#include "CSelectable.h"
#include "CSimPlane.h"
#include "CSimShape.h"
#include "CSimWind.h"
#include "CSimWorld.h"
#include "CSphere.h"
#include "CTransform.h"
#include "MeshFaces.h"
#include "rig/create.h"

#include <algorithm>
#include <cmath>

namespace rig {
namespace sim {
namespace {

void fillPlaneMesh(const rigkit::ecs::CSimPlane& plane, rigkit::ecs::CMesh& mesh,
				   float half = 12.f) {
	glm::vec3 n = plane.normal;
	const float nlen = glm::length(n);
	if (nlen < 1e-6f) {
		n = {0.f, 1.f, 0.f};
	} else {
		n /= nlen;
	}
	glm::vec3 t = glm::abs(n.y) < 0.9f ? glm::cross(n, glm::vec3{0.f, 1.f, 0.f})
									   : glm::cross(n, glm::vec3{1.f, 0.f, 0.f});
	t = glm::normalize(t);
	const glm::vec3 b = glm::cross(n, t);
	const glm::vec3 c = n * plane.offset;
	mesh.mode = rigkit::ecs::CMesh::Mode::Triangles;
	mesh.positions = {c - t * half - b * half, c + t * half - b * half, c - t * half + b * half,
					  c + t * half + b * half};
	mesh.indices = {0, 1, 2, 1, 3, 2};
	mesh.revision = 0;
	rigkit::ecs::meshFinishFaces(mesh);
}

} // namespace

void fillClothMesh(const rigkit::ecs::CSimCloth& cloth, rigkit::ecs::CMesh& mesh) {
	const int cols = std::max(2, cloth.cols);
	const int rows = std::max(2, cloth.rows);
	const float spacing = std::max(1e-4f, cloth.spacing);
	mesh.mode = rigkit::ecs::CMesh::Mode::Triangles;
	mesh.positions.resize(static_cast<size_t>(cols * rows));
	for (int r = 0; r < rows; ++r) {
		for (int c = 0; c < cols; ++c) {
			mesh.positions[static_cast<size_t>(r * cols + c)] =
				cloth.right * (spacing * static_cast<float>(c)) +
				cloth.down * (spacing * static_cast<float>(r));
		}
	}
	mesh.indices.clear();
	mesh.indices.reserve(static_cast<size_t>((cols - 1) * (rows - 1) * 6));
	for (int r = 0; r + 1 < rows; ++r) {
		for (int c = 0; c + 1 < cols; ++c) {
			const uint32_t i00 = static_cast<uint32_t>(r * cols + c);
			const uint32_t i10 = i00 + 1;
			const uint32_t i01 = static_cast<uint32_t>((r + 1) * cols + c);
			const uint32_t i11 = i01 + 1;
			mesh.indices.push_back(i00);
			mesh.indices.push_back(i01);
			mesh.indices.push_back(i10);
			mesh.indices.push_back(i10);
			mesh.indices.push_back(i01);
			mesh.indices.push_back(i11);
		}
	}
	mesh.revision = 0;
	rigkit::ecs::meshFinishFaces(mesh);
}

entt::entity makeWorld(rigkit::MEcs& ecs, glm::vec3 gravity, int substeps,
					   const std::string& name) {
	auto e = ecs.createEntity(name.empty() ? "sim-world" : name);
	rigkit::ecs::CSimWorld world;
	world.gravity = gravity;
	world.substeps = std::max(1, substeps);
	ecs.addComponent(e, world);
	return e;
}

entt::entity makeWorld(glm::vec3 gravity, int substeps, const std::string& name) {
	auto* ecs = currentEcs();
	return ecs ? makeWorld(*ecs, gravity, substeps, name) : entt::null;
}

entt::entity makeWind(rigkit::MEcs& ecs, glm::vec3 direction, float strength,
					  const std::string& name) {
	auto e = ecs.createEntity(name.empty() ? "sim-wind" : name);
	rigkit::ecs::CSimWind wind;
	wind.direction = direction;
	wind.strength = strength;
	ecs.addComponent(e, wind);
	return e;
}

entt::entity makeWind(glm::vec3 direction, float strength, const std::string& name) {
	auto* ecs = currentEcs();
	return ecs ? makeWind(*ecs, direction, strength, name) : entt::null;
}

entt::entity makePlane(rigkit::MEcs& ecs, glm::vec3 normal, float offset,
					   const rigkit::ecs::CDrawStyle& style, const std::string& name) {
	auto e = ecs.createEntity(name.empty() ? "sim-plane" : name);
	rigkit::ecs::CSimPlane plane;
	plane.normal = normal;
	plane.offset = offset;
	ecs.addComponent(e, plane);
	rigkit::ecs::CTransform xf;
	ecs.addComponent(e, xf);
	rigkit::ecs::CMesh mesh;
	fillPlaneMesh(plane, mesh);
	ecs.addComponent(e, mesh);
	ecs.addComponent(e, style);
	ecs.addComponent(e, rigkit::ecs::CSelectable{});
	return e;
}

entt::entity makePlane(glm::vec3 normal, float offset, const rigkit::ecs::CDrawStyle& style,
					   const std::string& name) {
	auto* ecs = currentEcs();
	return ecs ? makePlane(*ecs, normal, offset, style, name) : entt::null;
}

entt::entity makeCloth(rigkit::MEcs& ecs, int cols, int rows, float spacing, glm::vec3 origin,
					   rigkit::ecs::CSimCloth::Pin pin, const rigkit::ecs::CDrawStyle& style,
					   const std::string& name) {
	auto e = ecs.createEntity(name.empty() ? "sim-cloth" : name);
	rigkit::ecs::CSimCloth cloth;
	cloth.cols = std::max(2, cols);
	cloth.rows = std::max(2, rows);
	cloth.spacing = std::max(1e-4f, spacing);
	cloth.origin = origin;
	cloth.pin = pin;
	ecs.addComponent(e, cloth);
	rigkit::ecs::CTransform xf;
	xf.position = origin;
	ecs.addComponent(e, xf);
	rigkit::ecs::CMesh mesh;
	fillClothMesh(cloth, mesh);
	ecs.addComponent(e, mesh);
	ecs.addComponent(e, style);
	ecs.addComponent(e, rigkit::ecs::CSelectable{});
	return e;
}

entt::entity makeCloth(int cols, int rows, float spacing, glm::vec3 origin,
					   rigkit::ecs::CSimCloth::Pin pin, const rigkit::ecs::CDrawStyle& style,
					   const std::string& name) {
	auto* ecs = currentEcs();
	return ecs ? makeCloth(*ecs, cols, rows, spacing, origin, pin, style, name) : entt::null;
}

entt::entity makeSphere(rigkit::MEcs& ecs, glm::vec3 position, float radius, float mass,
						glm::vec3 velocity, const rigkit::ecs::CDrawStyle& style,
						const std::string& name) {
	auto e = ecs.createEntity(name.empty() ? "sim-sphere" : name);
	rigkit::ecs::CTransform xf;
	xf.position = position;
	ecs.addComponent(e, xf);
	rigkit::ecs::CRigidbody body;
	body.mass = std::max(1e-4f, mass);
	body.velocity = velocity;
	ecs.addComponent(e, body);
	rigkit::ecs::CSimShape shape;
	shape.kind = rigkit::ecs::CSimShape::Kind::Sphere;
	shape.radius = std::max(1e-4f, radius);
	ecs.addComponent(e, shape);
	rigkit::ecs::CSphere vis;
	vis.radius = shape.radius;
	vis.subdivisions = 2;
	ecs.addComponent(e, vis);
	ecs.addComponent(e, style);
	ecs.addComponent(e, rigkit::ecs::CSelectable{});
	return e;
}

entt::entity makeSphere(glm::vec3 position, float radius, float mass, glm::vec3 velocity,
						const rigkit::ecs::CDrawStyle& style, const std::string& name) {
	auto* ecs = currentEcs();
	return ecs ? makeSphere(*ecs, position, radius, mass, velocity, style, name) : entt::null;
}

entt::entity makeParticleEmitter(rigkit::MEcs& ecs, glm::vec3 position, float rate, float lifetime,
								 int maxParticles, const std::string& name) {
	auto e = ecs.createEntity(name.empty() ? "particle-emitter" : name);
	rigkit::ecs::CTransform xf;
	xf.position = position;
	ecs.addComponent(e, xf);
	rigkit::ecs::CParticleEmitter em;
	em.rate = std::max(0.f, rate);
	em.lifetime = std::max(1e-3f, lifetime);
	em.maxParticles = std::max(1, maxParticles);
	ecs.addComponent(e, em);
	ecs.addComponent(e, rigkit::ecs::CRenderBlend{});
	ecs.addComponent(e, rigkit::ecs::CSelectable{});
	return e;
}

entt::entity makeParticleEmitter(glm::vec3 position, float rate, float lifetime, int maxParticles,
								 const std::string& name) {
	auto* ecs = currentEcs();
	return ecs ? makeParticleEmitter(*ecs, position, rate, lifetime, maxParticles, name)
			   : entt::null;
}

} // namespace sim
} // namespace rig
