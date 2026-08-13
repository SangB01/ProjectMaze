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

void Timer::Reset()
{
	elapsedTime = 0.0f;
}

void Timer::SetTargetTime(float targetTime)
{
	this->targetTime = targetTime;

	elapsedTime = 0.0f;
}
