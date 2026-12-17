#include "Display/window.h"

Display::Window::Window() {
	createWindow();
}

void Display::Window::performService() {
	handleEvents();
}

void Display::Window::registerCommands() {
}

void Display::Window::createWindow() {

}
