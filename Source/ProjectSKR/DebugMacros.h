#pragma once
#include "DrawDebugHelpers.h"

#define DEBUG_LOG(TEXT) if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::White, TEXT);
#define DEBUG_ERR(TEXT) if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, TEXT);
#define DEBUG_WARN(TEXT) if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, TEXT);
#define DRAW_SPHERE(Location) if (GetWorld()) DrawDebugSphere(GetWorld(), Location, 20, 12, FColor::Red, true);