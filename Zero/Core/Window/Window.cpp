#include "pch.h"
#include "Window.h"

namespace zero {

bool Window::ProcessEvents() {
	return ProcessMessage() == 0;
}

}
