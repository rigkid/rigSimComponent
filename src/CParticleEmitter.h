#pragma once

#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Particle emitter recipe. Speaks `rig.sim.particle_emitter`.
 * @details Authored spawn settings only - live particle buffers are runtime
 * state owned by **rigParticles** (`registry().ctx()`) and never serialized.
 * Reopening a `.rig` document restarts the emitter empty.
 *
 * Particles spawn from `CTransform` on the same entity, inside `shape` when
 * not `Point` (`Grid` spawns a `spriteCols x spriteRows` tile plane; `Mesh`
 * samples triangles from `CMesh` on the same entity or its parent). Compose
 * `CRenderVisibility` to hide/show, `CRenderBlend` for `Normal` vs `Add`
 * blending and opacity, and `CAssetRef` (kind image) - or `spriteAsset`
 * pointing at a shared `CAssetRef` resource row - for a custom sprite / atlas
 * texture when `sprite == Sprite::Textured`.
 *
 * `hasGravity` false inherits scene ambient gravity from `CSimWorld` (and
 * omits `gravity` on the wire). `hasSeed` false lets the host pick any RNG
 * sequence (and omits `seed` on the wire). Host authoring controls (`speed`,
 * `startSize`, `endSize`, `sprite`, `spriteCols`, `spriteRows`, `spriteUvRect`,
 * `spin`, `align`, `turbulence`, `radialSymmetry`, `showSkeleton`, ...) travel
 * separately under `x.rigkit.sim.particle_emitter_ext`.
 */
struct CParticleEmitter {
	enum class Shape : int { Point = 0, Sphere = 1, Box = 2, Cone = 3, Grid = 4, Mesh = 5 };
	enum class Sprite : int {
		SoftDisc = 0,
		HardDisc = 1,
		Ring = 2,
		Spark = 3,
		Textured = 4,
		DataPoint = 5,
		MeshFace = 6
	};
	enum class SpriteFrameMode : int { Lifetime = 0, Loop = 1, Random = 2, Grid = 3 };
	enum class Align : int { Camera = 0, Velocity = 1 };
	enum class SkeletonOrder : int { Behind = 0, Over = 1, Only = 2 };

	// ---- Contract fields (`rig.sim.particle_emitter`) ----
	/// Particles spawned per second.
	float rate = 40.f;
	/// Seconds each particle survives.
	float lifetime = 2.0f;
	/// Hard cap on live particles for this emitter.
	int maxParticles = 1000;
	/// Override scene ambient gravity (`CSimWorld`) when true.
	bool hasGravity = false;
	/// Per-emitter acceleration applied to every particle when `hasGravity` is true.
	glm::vec3 gravity{0.f, -9.81f, 0.f};
	/// 0-1, fraction of velocity lost per second.
	float damping = 0.0f;
	/// Colour at spawn (RGBA 0..1).
	float startRgba[4] = {1.f, 0.85f, 0.35f, 1.f};
	/// Colour at death (RGBA 0..1); interpolated over the lifetime.
	float endRgba[4] = {1.f, 0.20f, 0.05f, 0.f};
	/// Emission volume shape (`point`, `sphere`, `box`, `cone`).
	Shape shape = Shape::Point;
	/// Sphere: `x` = radius. Box: full extents. Cone: `x` = base radius, `y` = height.
	glm::vec3 shapeSize{0.5f, 1.0f, 0.5f};
	/// Request a repeatable RNG sequence from `seed` when true.
	bool hasSeed = false;
	/// Host RNG start integer when `hasSeed` is true.
	int seed = 0;

	// ---- Host authoring fields (`x.rigkit.sim.particle_emitter_ext`) ----
	/// Pause spawning while letting live particles finish their lifetime.
	bool emitting = true;
	/// Emitter layer draw order (lower draws behind higher).
	int drawOrder = 0;
	/// True = particles detach into world space; false = follow emitter transform.
	bool worldSpace = true;
	/// Initial launch speed along emitter local +Y (or shape normal).
	float speed = 3.0f;
	/// Plus/minus random speed variation around `speed`.
	float speedSpread = 0.8f;
	/// World-unit billboard diameter at spawn.
	float startSize = 0.14f;
	/// World-unit billboard diameter at death.
	float endSize = 0.02f;
	/// 0-1 per-particle size variation around the lifetime curve.
	float sizeSpread = 0.0f;
	/// Secondary spawn colour blended across space/seed when `colorSpread > 0`.
	float midRgba[4] = {0.98f, 0.45f, 0.22f, 0.95f};
	/// 0-1 spatial/random blend between `startRgba` and `midRgba` before fading to `endRgba`.
	float colorSpread = 0.0f;
	/// Procedural SDF shape or `Textured` (samples `spriteAsset` or `CAssetRef` on this entity).
	Sprite sprite = Sprite::SoftDisc;
	/// Optional entity ref carrying `CAssetRef` (Kind::Image); `entt::null` falls back to `CAssetRef` on this entity.
	entt::entity spriteAsset = entt::null;
	/// Columns in a sprite sheet / texture atlas (`1` = whole image).
	int spriteCols = 1;
	/// Rows in a sprite sheet / texture atlas (`1` = whole image).
	int spriteRows = 1;
	/// How atlas cells map to particles (`Lifetime`, `Loop`, `Random`, or `Grid` tile shatter).
	SpriteFrameMode spriteFrameMode = SpriteFrameMode::Lifetime;
	/// Playback rate in frames per second when `spriteFrameMode == Loop`.
	float spriteFps = 12.0f;
	/// Normalized `(u0, v0, uSize, vSize)` sub-rect for atlas or live FBO sections.
	glm::vec4 spriteUvRect{0.f, 0.f, 1.f, 1.f};
	/// Base billboard angular velocity in rad/s (`Align::Camera`).
	float spin = 0.0f;
	/// Plus/minus random spin velocity (rad/s) and orientation spread (`Align::Camera`).
	float spinSpread = 0.0f;
	/// Camera-facing billboard or velocity-stretched streak.
	Align align = Align::Camera;
	/// Streak length scale when `align == Align::Velocity`.
	float stretch = 1.0f;
	/// 3D sinusoidal curl turbulence strength (world units / s^2).
	float turbulence = 0.0f;
	/// Spatial frequency of the turbulence field.
	float turbulenceFreq = 1.4f;
	/// Azimuthal fold symmetry around local Y (`1` = free 3D, `6` = hexagonal burst).
	int radialSymmetry = 1;
	/// Apply scene `CSimWind` entities when true.
	bool affectedByWind = true;
	/// Bounce off scene `CSimPlane` entities when true.
	bool collidePlanes = false;
	/// Bounce elasticity (`0..1`) when `collidePlanes` is true.
	float restitution = 0.4f;
	/// Particles spawned per burst (initial start, timer tick, trigger edge, or API burst).
	int burstCount = 0;
	/// Repeating burst timer in seconds while `emitting` is true (`0` = off).
	float burstInterval = 0.0f;
	/// Live trigger input (`> 0.5` rising edge fires `burstCount`). Patchable from Node Editor (`ref.float`) or sensors; not serialized.
	float burstTrigger = 0.0f;
	/// Minimum seconds between triggered bursts (debounces noisy sensors / onset pulses).
	float burstCooldown = 0.0f;

	// ---- Wireframe Skeleton / Plexus Overlay (`x.rigkit.sim.particle_emitter_ext`) ----
	/// Toggle GPU proximity wireframe skeleton connecting particle nodes on or off.
	bool showSkeleton = false;
	/// Draw skeleton behind particles (`Behind`), on top (`Over`), or hide particles (`Only`).
	SkeletonOrder skeletonOrder = SkeletonOrder::Behind;
	/// Max 3D world distance between two skeleton nodes to draw a connecting edge.
	float skeletonRadius = 1.8f;
	/// Number of evenly strided particle slots sampled as skeleton nodes (clamped 0..220).
	int skeletonSampleCount = 150;
	/// Screen-space line width in pixels for skeleton edges.
	float skeletonWidth = 1.2f;
	/// Skeleton edge colour and opacity (RGBA 0..1).
	float skeletonRgba[4] = {0.86f, 0.90f, 1.0f, 0.55f};
	/// Connect inner skeleton nodes back to the emitter hub for radial geometric spokes.
	bool skeletonRadialHub = true;

	std::vector<sProp> GetProperties() {
		static constexpr const char* kShapeNames[] = {"Point", "Sphere", "Box",
													  "Cone",  "Grid",	 "Mesh"};
		static constexpr const char* kSpriteNames[] = {"Soft Disc", "Hard Disc", "Ring",
													   "Spark",		"Textured",	 "Data Point",
													   "Mesh Face"};
		static constexpr const char* kSpriteFrameNames[] = {"Lifetime", "Loop", "Random", "Grid"};
		static constexpr const char* kAlignNames[] = {"Camera", "Velocity"};
		static constexpr const char* kSkeletonOrderNames[] = {"Behind", "Over", "Only"};
		return {
			{0, "Emitting", EPT_BOOL, &emitting},
			{1, "Draw Order", EPT_INT, &drawOrder},
			{2, "Show Skeleton", EPT_BOOL, &showSkeleton},
			{3, "Skeleton Order", EPT_ENUM, reinterpret_cast<int*>(&skeletonOrder),
			 kSkeletonOrderNames, 3},
			{4, "Skeleton Radius", EPT_FLOAT, &skeletonRadius},
			{5, "Skeleton Nodes", EPT_INT, &skeletonSampleCount},
			{6, "Skeleton Width", EPT_FLOAT, &skeletonWidth},
			{7, "Skeleton Color", EPT_COLOR, skeletonRgba},
			{8, "Skeleton Radial Hub", EPT_BOOL, &skeletonRadialHub},
			{9, "Radial Symmetry", EPT_INT, &radialSymmetry},
			{10, "Turbulence", EPT_FLOAT, &turbulence},
			{11, "Turbulence Freq", EPT_FLOAT, &turbulenceFreq},
			{12, "Rate (p/s)", EPT_FLOAT, &rate},
			{13, "Lifetime (s)", EPT_FLOAT, &lifetime},
			{14, "Max Particles", EPT_INT, &maxParticles},
			{15, "Burst Count", EPT_INT, &burstCount},
			{16, "Burst Interval (s)", EPT_FLOAT, &burstInterval},
			{17, "Burst Trigger", EPT_FLOAT, &burstTrigger},
			{18, "Burst Cooldown (s)", EPT_FLOAT, &burstCooldown},
			{19, "Shape", EPT_ENUM, reinterpret_cast<int*>(&shape), kShapeNames, 6},
			{20, "Shape Size", EPT_VEC3, &shapeSize},
			{21, "World Space", EPT_BOOL, &worldSpace},
			{22, "Speed", EPT_FLOAT, &speed},
			{23, "Speed Spread", EPT_FLOAT, &speedSpread},
			{24, "Gravity Override", EPT_BOOL, &hasGravity},
			{25, "Gravity", EPT_VEC3, &gravity},
			{26, "Damping", EPT_FLOAT, &damping},
			{27, "Wind", EPT_BOOL, &affectedByWind},
			{28, "Collide Planes", EPT_BOOL, &collidePlanes},
			{29, "Restitution", EPT_FLOAT, &restitution},
			{30, "Start Color", EPT_COLOR, startRgba},
			{31, "Mid Color", EPT_COLOR, midRgba},
			{32, "Color Spread", EPT_FLOAT, &colorSpread},
			{33, "End Color", EPT_COLOR, endRgba},
			{34, "Start Size", EPT_FLOAT, &startSize},
			{35, "End Size", EPT_FLOAT, &endSize},
			{36, "Size Spread", EPT_FLOAT, &sizeSpread},
			{37, "Sprite", EPT_ENUM, reinterpret_cast<int*>(&sprite), kSpriteNames, 7},
			{38, "Sprite Cols", EPT_INT, &spriteCols},
			{39, "Sprite Rows", EPT_INT, &spriteRows},
			{40, "Sprite Anim", EPT_ENUM, reinterpret_cast<int*>(&spriteFrameMode),
			 kSpriteFrameNames, 4},
			{41, "Sprite FPS", EPT_FLOAT, &spriteFps},
			{42, "Sprite UV Rect", EPT_VEC4, &spriteUvRect},
			{43, "Spin (rad/s)", EPT_FLOAT, &spin},
			{44, "Spin Spread", EPT_FLOAT, &spinSpread},
			{45, "Align", EPT_ENUM, reinterpret_cast<int*>(&align), kAlignNames, 2},
			{46, "Stretch", EPT_FLOAT, &stretch},
			{47, "Use Seed", EPT_BOOL, &hasSeed},
			{48, "Seed", EPT_INT, &seed},
		};
	}
};

} // namespace ecs
} // namespace rigkit

