#pragma once

#include "core/pack/IPack.h"

namespace rigkit {

/**
 * @brief Sim PODs. Data only.
 * @details `CRigidbody` speaks `rig.sim.rigidbody`. Cloth, wind, plane, and
 * shape are `x.rigkit.sim.*` extensions. Step is **rigPhysics**.
 */
class rigSimComponent : public IPack {
  public:
	rigSimComponent();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
