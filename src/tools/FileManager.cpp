#pragma once

#include <fstream>
#include <sstream>

#include "FileManager.h"
#include "../Logger/Logger.h"

std::string FileManager::LocalFileRead(const std::string &path) {
    std::ifstream file(path);
    if (!file) Logger::Err("Could not open " + path);

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
