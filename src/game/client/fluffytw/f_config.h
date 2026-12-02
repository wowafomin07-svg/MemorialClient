#pragma once

#include <engine/console.h>

#include <memory>

class FConfig
{
public:
	struct AimbotCfg
	{
		bool enabled = false;
		float fov = 90.0f;
		bool silent = false;
		bool hookVisible = false;
		bool edge = false;
		int scanType = 0;
		float accuracy = 4.0f;
	} aimbotCfg;

	struct EspCfg
	{
		bool enabled = false;
		bool drawFov = false;
	} espCfg;

	void RegisterCommands(IConsole *pConsole);
};

extern std::unique_ptr<FConfig> fConfig;
