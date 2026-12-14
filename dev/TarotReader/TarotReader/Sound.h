#pragma once
#include <string>

namespace Sound
{
	void Play(const std::string& fileName, bool async = true);
	void Loop(const std::string& fileName);
	void Stop();
	void PlayAndResume(const std::string& fileName);
}
