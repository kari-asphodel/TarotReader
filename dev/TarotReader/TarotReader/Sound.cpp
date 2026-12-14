#include "Sound.h"
#include "TarotConstants.h"

#include <Windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

void Sound::Play(const std::string& fileName, bool async)
{
	DWORD flags = SND_FILENAME | SND_NODEFAULT;

	if (async)
	{
		flags |= SND_ASYNC;
	}
	else
	{
		flags |= SND_SYNC;
	}
	PlaySoundA(fileName.c_str(), nullptr, flags);
}

void Sound::Loop(const std::string& fileName)
{
	PlaySoundA(fileName.c_str(), nullptr, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
}
void Sound::Stop()
{
	PlaySoundA(nullptr, nullptr, 0);
}
void Sound::PlayAndResume(const std::string& fileName)
{
	Play(fileName, false);
	Loop(TarotConstants::AmbientSound);
}