#include "Easing.h"

#include "Kismet/KismetMathLibrary.h"

float FEasing::ApplyEasing(EEasingFunc::Type EasingType, float Alpha)
{
	Alpha = FMath::Clamp(Alpha, 0.f, 1.f);

	switch (EasingType)
	{
	case EEasingFunc::Linear:
		return Alpha;

	case EEasingFunc::Step:
		return Alpha < 1.f ? 0.f : 1.f;

	case EEasingFunc::SinusoidalIn:
		return 1.f - FMath::Cos((Alpha * PI) / 2.f);

	case EEasingFunc::SinusoidalOut:
		return FMath::Sin((Alpha * PI) / 2.f);

	case EEasingFunc::SinusoidalInOut:
		return -(FMath::Cos(PI * Alpha) - 1.f) / 2.f;

	case EEasingFunc::EaseIn:
		return FMath::Pow(Alpha, 2.f);

	case EEasingFunc::EaseOut:
		return 1.f - FMath::Pow(1.f - Alpha, 2.f);

	case EEasingFunc::EaseInOut:
		return FMath::InterpEaseInOut(0.f, 1.f, Alpha, 2.f);

	case EEasingFunc::ExpoIn:
		return Alpha == 0.f ? 0.f : FMath::Pow(2.f, 10.f * (Alpha - 1.f));

	case EEasingFunc::ExpoOut:
		return Alpha == 1.f ? 1.f : 1.f - FMath::Pow(2.f, -10.f * Alpha);

	case EEasingFunc::ExpoInOut:
		if (Alpha == 0.f) return 0.f;
		if (Alpha == 1.f) return 1.f;
		if (Alpha < 0.5f) return FMath::Pow(2.f, 20.f * Alpha - 10.f) / 2.f;
		return (2.f - FMath::Pow(2.f, -20.f * Alpha + 10.f)) / 2.f;

	case EEasingFunc::CircularIn:
		return 1.f - FMath::Sqrt(1.f - FMath::Pow(Alpha, 2.f));

	case EEasingFunc::CircularOut:
		return FMath::Sqrt(1.f - FMath::Pow(Alpha - 1.f, 2.f));

	case EEasingFunc::CircularInOut:
		if (Alpha < 0.5f)
			return (1.f - FMath::Sqrt(1.f - 4.f * Alpha * Alpha)) / 2.f;
		return (FMath::Sqrt(1.f - FMath::Pow(-2.f * Alpha + 2.f, 2.f)) + 1.f) / 2.f;

	default:
		return Alpha;
	}
}
