#include "MyGameMode.h"
#include "MyPlayerController.h"

AMyGameMode::AMyGameMode()
{
	DefaultPawnClass = AMyPlayerController::StaticClass();
}