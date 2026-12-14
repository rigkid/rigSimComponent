#include "rigSimComponent.h"

#include "core/RigKitEngine.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "CParticleEmitter.h"
#include "CRigidbody.h"
#include "CSimCloth.h"
#include "CSimPlane.h"
#include "CSimShape.h"
#include "CSimWind.h"
#include "CSimWorld.h"

#include <spdlog/spdlog.h>

namespace rigkit {

rigSimComponent::rigSimComponent() : IPack("rigSimComponent") {}

bool rigSimComponent::init() {
	spdlog::info("[rigSimComponent] init (data-only)");
	return true;
}

void rigSimComponent::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}

	ecs->registerComponent<ecs::CRigidbody>("Rigidbody", true);
	ecs->registerComponent<ecs::CParticleEmitter>("ParticleEmitter", true);
	ecs->registerComponent<ecs::CSimWorld>("SimWorld", true);
	ecs->registerComponent<ecs::CSimWind>("SimWind", true);
	ecs->registerComponent<ecs::CSimPlane>("SimPlane", true);
	ecs->registerComponent<ecs::CSimCloth>("SimCloth", true);
	ecs->registerComponent<ecs::CSimShape>("SimShape", true);
	spdlog::info("[rigSimComponent] announced sim PODs");
}

} // namespace rigkit

namespace {
struct rigSimComponentRegistrar {
	rigSimComponentRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigSimComponent", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigSimComponent>());
		});
	}
};
static rigSimComponentRegistrar rigSimComponent_auto_reg;
} // namespace
