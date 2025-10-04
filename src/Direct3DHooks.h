#pragma once

enum D3DhkStatus : int {
	FNC_KIEROINIT_failed = -2,
	HK_EndScene_failed = -42,
	HK_Reset_failed = -16,
	HK_ALL_failed = -1,
	HK_ALL_unknown = 0,

	HK_ALL_success = 1,

};
#define tostr(i) #i

inline const char* getstrstatus(int i) {
	if (i == FNC_KIEROINIT_failed)
		return tostr(FNC_KIEROINIT_failed);
	if (i == HK_EndScene_failed)
		return tostr(HK_EndScene_failed);
	if (i == HK_Reset_failed)
		return tostr(HK_Reset_failed);
	if (i == HK_ALL_failed)
		return tostr(HK_ALL_failed);
	if (i == HK_ALL_unknown)
		return tostr(HK_ALL_unknown);
	if (i == HK_ALL_success)
		return tostr(HK_ALL_success);
	
	return "errorcode_undefined";
}

namespace d3dhk {
	int hook();
	void unhook();


}