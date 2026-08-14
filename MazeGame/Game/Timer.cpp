#include "Timer.h"

Timer::Timer(float targetTime)
	: elapsedTime(0.0f), targetTime(targetTime)
{
}

void Timer::Tick(float deltaTime)
{
	if (IsTimeOut()) {
		elapsedTime = targetTime;
		return;
	}

	elapsedTime += deltaTime;

	if (elapsedTime >= targetTime) {
		elapsedTime = targetTime;
	}
}

