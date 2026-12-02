#include "f_config.h"

#include <algorithm>

namespace
{
void ConSetBool(IConsole::IResult *pResult, void *pUserData)
{
	*static_cast<bool *>(pUserData) = pResult->GetInteger(0) != 0;
}

void ConSetFov(IConsole::IResult *pResult, void *pUserData)
{
	*static_cast<float *>(pUserData) = std::clamp(pResult->GetFloat(0), 1.0f, 180.0f);
}

void ConSetAccuracy(IConsole::IResult *pResult, void *pUserData)
{
	*static_cast<float *>(pUserData) = std::clamp(pResult->GetFloat(0), 1.0f, 20.0f);
}

void ConSetScanType(IConsole::IResult *pResult, void *pUserData)
{
	*static_cast<int *>(pUserData) = std::clamp(pResult->GetInteger(0), 0, 2);
}
}

void FConfig::RegisterCommands(IConsole *pConsole)
{
	pConsole->Register("memorial_aim", "i[0/1]", CFGFLAG_CLIENT, ConSetBool, &aimbotCfg.enabled, "Enable MemorialClient aim assist");
	pConsole->Register("memorial_silent", "i[0/1]", CFGFLAG_CLIENT, ConSetBool, &aimbotCfg.silent, "Toggle silent aim mode");
	pConsole->Register("memorial_hook_visible", "i[0/1]", CFGFLAG_CLIENT, ConSetBool, &aimbotCfg.hookVisible, "Toggle visible hook assist");
	pConsole->Register("memorial_edge_scan", "i[0/1]", CFGFLAG_CLIENT, ConSetBool, &aimbotCfg.edge, "Toggle edge scanning");
	pConsole->Register("memorial_fov", "f[1-180]", CFGFLAG_CLIENT, ConSetFov, &aimbotCfg.fov, "Set aim assist field of view");
	pConsole->Register("memorial_accuracy", "f[1-20]", CFGFLAG_CLIENT, ConSetAccuracy, &aimbotCfg.accuracy, "Set aim scan accuracy");
	pConsole->Register("memorial_scan_type", "i[0-2]", CFGFLAG_CLIENT, ConSetScanType, &aimbotCfg.scanType, "Set aim scan type");
	pConsole->Register("memorial_esp", "i[0/1]", CFGFLAG_CLIENT, ConSetBool, &espCfg.enabled, "Enable MemorialClient visuals");
	pConsole->Register("memorial_draw_fov", "i[0/1]", CFGFLAG_CLIENT, ConSetBool, &espCfg.drawFov, "Draw aim field of view");
}
