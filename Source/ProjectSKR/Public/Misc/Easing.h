#pragma once

namespace EEasingFunc
{
	enum Type : int;
}

class FEasing
{
public:
	static float ApplyEasing(EEasingFunc::Type EasingType, float Alpha);
};
