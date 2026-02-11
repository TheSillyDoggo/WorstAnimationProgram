#pragma once

#include <string>

class Window
{
    protected:
        void* glfwContext = nullptr;
        std::string title = "";
        static inline Window* instance = nullptr;

    public:
        static Window* create();
        static Window* getInstance();

        void run();

        void setTitle(const std::string& title);
        const std::string& getTitle();

        int getWindowWidth();
        int getWindowHeight();

        virtual void onDraw();
        virtual bool init();
};