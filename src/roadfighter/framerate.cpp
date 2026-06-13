#include "framerate.h"

FrameRate* FrameRate::fRate = NULL;

FrameRate::FrameRate()
{
	speedFactor = 0.0;
	timeElapsed = 0;
}

void FrameRate::init(float tfps)
{
  targetFPS = tfps;
  QueryPerformanceCounter(&frameDelay);
  QueryPerformanceFrequency(&ticksPerSecond);
}

void FrameRate::setSpeedFactor()
{
  QueryPerformanceCounter(&currentTicks);

  timeElapsed = (unsigned int)(((currentTicks.QuadPart - frameDelay.QuadPart) * 1000) / ticksPerSecond.QuadPart);
  //This frame's length out of desired length
  speedFactor = (float)timeElapsed / (1000.0f / targetFPS);
  fps = targetFPS / speedFactor;
  if (speedFactor <= 0)
    speedFactor = 1;

  frameDelay = currentTicks;
}

float FrameRate::getSpeedFactor()
{
  return speedFactor;
}

void FrameRate::setTimeElapsed(unsigned int ms)
{
  timeElapsed = ms;
}

unsigned int FrameRate::getTimeElapsed()
{
  return timeElapsed;
}

FrameRate* FrameRate::getInstance()
{
	if(fRate == NULL)
	{
		fRate = new FrameRate();
	}
	return fRate;
}

