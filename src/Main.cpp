#include <ImGuiWindow.hpp>
#include <ImGuiSubWindow.hpp>
#include "imgui.h"
#include "CanvasManager.hpp"
#include "Windows/TimelineWindow.hpp"
#include <AnimManager.hpp>
#include "Windows/ToolboxWindow.hpp"

int main()
{
    ImGuiWindow* wnd = nullptr;

    std::vector<ImGuiSubWindow*> subWindows = {};
    subWindows.push_back(TimelineWindow::create());
    subWindows.push_back(ToolboxWindow::create());

    wnd = ImGuiWindow::create([&wnd, &subWindows]
    {
        CanvasManager::get()->visit();

        for (auto sub : subWindows)
        {
            sub->draw();
        }

        AnimManager::get()->updatePlayback();

        // ImGui::ShowDemoWindow();
    });

    wnd->setTitle("Epic Animation Software!");

    wnd->run();
    return 0;
}