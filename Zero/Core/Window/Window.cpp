#include "pch.h"
#include "Window.h"

bool Window::ProcessEvents() {
	return ProcessMessage() == 0;
}