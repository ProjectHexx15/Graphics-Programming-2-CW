#pragma once
#include <string>

#include "Model.h"
#include "obj_loader.h"

// Convers obj models into assets for the application
class ObjectLoader
{
public:
	static Model LoadObj(const std::string& filepath);
};
