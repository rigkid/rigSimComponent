#pragma once
#include <string>
#include "core/U_core.h"

class SimDataApp : public rigkit::IApp {
  public:
	SimDataApp() {
		window().width = 800;
		window().height = 600;
		window().title = "rigSimComponent - simdata";
	}
	void parseCommandLineArgs(const rigkit::CommandLineArgs& args) override;
	void setup() override;
	void update(float dt) override;
	void draw() override {}

  private:
	std::string m_shotPath;
	int m_shotFrame = -1;
	int m_frame = 0;
};
