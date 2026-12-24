#pragma once
#include <iostream>
#include <string>
#include <filesystem>
#include <stdexcept>

using Text = std::wstring;
namespace fs = std::filesystem;
using std::wcin;
using std::wcout;

void console();
void trace(const wchar_t* type, const wchar_t* action, const void* p);
Text trim(const Text& s);
Text checked(const Text& s);
Text ask(const Text& label);
int number(const Text& label, int low, int high);
int parseInt(const Text& s, int low, int high);
Text lower(Text s);
Text readText(const fs::path& path);
void writeText(const fs::path& path, const Text& data);
void error(const std::exception& e);
