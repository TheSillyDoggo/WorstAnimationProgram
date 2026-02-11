#include "Window.hpp"
#include <GLFW/glfw3.h>

Window* Window::create()
{
    auto pRet = new Window();
    
    if (pRet->init())
    {
        return pRet;
    }

    delete pRet;
    return nullptr;
}

Window* Window::getInstance()
{
    return instance;
}

void Window::onDraw()
{

}

bool Window::init()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_FOCUSED, 1);
    glfwWindowHint(0x2000C, 1);

    glfwContext = glfwCreateWindow(1920, 1080, "", nullptr, nullptr);

    if (!glfwContext)
    {
        return false;
    }

    glfwMakeContextCurrent(reinterpret_cast<GLFWwindow*>(glfwContext));
    glfwSwapInterval(1);

    instance = this;
    return true;
}

void Window::run()
{
    bool isRunning = true;

    auto window = reinterpret_cast<GLFWwindow*>(glfwContext);
    while (!glfwWindowShouldClose(window) && isRunning)
    {
        glfwPollEvents();
        onDraw();
        glfwSwapBuffers(window);
    }
}

void Window::setTitle(const std::string& title)
{
    this->title = title;

    glfwSetWindowTitle(reinterpret_cast<GLFWwindow*>(glfwContext), title.c_str());
}

const std::string& Window::getTitle()
{
    return title;
}

int Window::getWindowWidth()
{
    int ret = 0;
    glfwGetWindowSize(reinterpret_cast<GLFWwindow*>(glfwContext), &ret, nullptr);
    return ret;
}

int Window::getWindowHeight()
{
    int ret = 0;
    glfwGetWindowSize(reinterpret_cast<GLFWwindow*>(glfwContext), nullptr, &ret);
    return ret;
}