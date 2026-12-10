#include "rendering/U_gladGlfw.h"

#include "app.h"

#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "core/util/CommandLineArgs.h"
#include "CLight.h"
#include "CTransform.h"
#include "rig.h"
#include "rig3D.h"
#include "rigComponent.h"
#include "rigRender3D.h"
#include "rigSimComponent.h"
#include "rigSystems.h"
#include "simCreate.h"

#include <algorithm>
#include <spdlog/spdlog.h>
#include <vector>

#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "third_party/glfw/deps/stb_image_write.h"

void SimDataApp::parseCommandLineArgs(const rigkit::CommandLineArgs& args) {
	IApp::parseCommandLineArgs(args);
	if (auto path = args.getValue("shot")) {
		m_shotPath = *path;
		m_shotFrame = 12;
		settings().graphics.showFps = false;
	}
}

void SimDataApp::setup() {
	spdlog::info("simdata - cloth recipe at rest");
	m_engine->setClearColor(0.06f, 0.07f, 0.10f, 1.0f);

	auto* packs = m_engine->getPackManager();
	if (!packs) {
		return;
	}
	packs->registerPack<rigkit::rigComponent>();
	packs->registerPack<rigkit::rigSimComponent>();
	packs->registerPack<rigkit::rigSystems>();
	packs->registerPack<rigkit::rig3D>();
	packs->registerPack<rigkit::rigRender3D>();
	packs->initAll();
	packs->setupAll();

	auto* ecs = m_engine->getECSManager();
	if (!ecs) {
		return;
	}

	rig::sim::makeWorld(*ecs);
	rig::sim::makePlane(*ecs);
	rig::sim::makeCloth(*ecs);
	rig::sim::makeSphere(*ecs, {0.4f, 6.2f, 0.3f});

	auto cam = rig::makeCamera(*ecs, {7.5f, 5.5f, 11.f}, true, "sim-camera");
	rig::lookAt(ecs->getComponent<rigkit::ecs::CTransform>(cam), {7.5f, 5.5f, 11.f},
				{1.5f, 2.2f, 0.f});

	auto light =
		rig::makeLight(*ecs, {6.f, 10.f, 8.f}, rigkit::ecs::CLight::Type::Directional, "sim-light");
	rig::lookAt(ecs->getComponent<rigkit::ecs::CTransform>(light), {6.f, 10.f, 8.f},
				{1.5f, 2.2f, 0.f});
	auto& L = ecs->getComponent<rigkit::ecs::CLight>(light);
	L.intensity = 1.15f;
	L.ambient = 0.32f;
}

void SimDataApp::update(float) {
	if (m_shotPath.empty() || m_shotFrame < 0) {
		return;
	}
	++m_frame;
	if (m_frame < m_shotFrame) {
		return;
	}

	const int fbW = m_engine->getFramebufferWidth();
	const int fbH = m_engine->getFramebufferHeight();
	if (fbW <= 0 || fbH <= 0 || m_frame < 2) {
		return;
	}
	std::vector<unsigned char> rgba(static_cast<size_t>(fbW) * static_cast<size_t>(fbH) * 4u);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glReadBuffer(GL_FRONT);
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	glFinish();
	glReadPixels(0, 0, fbW, fbH, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
	std::vector<unsigned char> flipped(rgba.size());
	const size_t row = static_cast<size_t>(fbW) * 4u;
	for (int y = 0; y < fbH; ++y) {
		const unsigned char* src = rgba.data() + static_cast<size_t>(fbH - 1 - y) * row;
		unsigned char* dst = flipped.data() + static_cast<size_t>(y) * row;
		std::copy(src, src + row, dst);
	}
	if (!stbi_write_png(m_shotPath.c_str(), fbW, fbH, 4, flipped.data(), static_cast<int>(row))) {
		spdlog::error("simdata --shot failed: {}", m_shotPath);
	} else {
		spdlog::info("simdata wrote {}", m_shotPath);
	}
	if (GLFWwindow* win = m_engine->getWindow()) {
		glfwSetWindowShouldClose(win, GLFW_TRUE);
	}
	m_shotFrame = -1;
}
