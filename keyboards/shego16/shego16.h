#pragma once

#include "quantum.h"

// Custom 4x4 ortho layout macro for cav16 (15 keys, encoder knob in top right)
#define LAYOUT_cav1( \
	k00, k01, k02, \
	k10, k11, k12, k13, \
	k20, k21, k22, k23, \
	k30, k31, k32, k33  \
) \
	{ \
		{ k00, k01, k02, KC_NO }, \
		{ k10, k11, k12, k13 }, \
		{ k20, k21, k22, k23 }, \
		{ k30, k31, k32, k33 }  \
	}

