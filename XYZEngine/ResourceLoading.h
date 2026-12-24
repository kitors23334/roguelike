#pragma once

#include "Logger.h"
#include <cassert>
#include <cstdlib>
#include <string>

namespace XYZEngine
{
	inline void CheckResourceLoad(bool loaded, const std::string& path)
	{
		if (!loaded)
		{
			LOG_FILE_ERROR("Failed to load file: " + path);
			assert(loaded && "Failed to load resource file");
			std::abort();
		}

		LOG_FILE_INFO("Loaded file: " + path);
	}
}
