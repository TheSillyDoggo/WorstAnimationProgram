#include "CanvasManager.hpp"
#include <AnimManager.hpp>
#include <fmt/format.h>
#include "Windows/ToolboxWindow.hpp"

CanvasManager* CanvasManager::get()
{
    static CanvasManager* instance = nullptr;

    if (!instance)
        instance = new CanvasManager();

    return instance;
}

void CanvasManager::visit()
{
    auto man = AnimManager::get();

    ImGuiIO* io = &ImGui::GetIO();

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io->DisplaySize);
    ImGui::Begin("Canvas", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoDocking);

    auto drawList = ImGui::GetWindowDrawList();
    
    ImVec2 size = ImVec2(1280, 720);
    ImVec2 center = ImVec2(io->DisplaySize.x / 2, io->DisplaySize.y / 2);

    ImVec2 bl = ImVec2(center.x - size.x / 2, center.y - size.y / 2);
    ImVec2 tr = ImVec2(center.x + size.x / 2, center.y + size.y / 2);

    drawList->AddRectFilled(
        bl,
        tr,
    ImColor(255, 255, 255, 255));

    ImGui::SetCursorPos(ImVec2(10, 10));
    auto mouse = posToCanvas(ImGui::GetMousePos(), bl, tr);

    ImGui::Text("%s", fmt::format("cells displayed: {}, mouseX: {:02}, mouseY: {:02}", man->getDisplayedCells(man->getCurrentFrame()).size(), (int)mouse.x, (int)mouse.y).c_str());
    ImGui::Text("Controls: Space - Toggle Playback, Q - Prev Frame, E - Next Frame");

    for (auto cell : man->getDisplayedCells(man->getCurrentFrame()))
    {
        drawList->AddImage(cell->getTexture(), bl, tr);
    }

    updateClick(bl, tr);

    ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
    ImGui::DockSpace(ImGui::GetID("Dockspace"));
    ImGui::PopStyleColor(1);
    ImGui::PopStyleVar();
    ImGui::End();
}

void CanvasManager::updateClick(ImVec2 bottomLeft, ImVec2 topRight)
{
    auto mouse = posToCanvas(ImGui::GetMousePos(), bottomLeft, topRight);
    auto toolbox = ToolboxWindow::get();

    switch (ToolboxWindow::get()->getTool())
    {
        case ToolboxTool::Pencil:
            if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
            {
                if (auto cell = AnimManager::get()->getSelectedCell())
                {
                    cell->setPixels({{
                        (unsigned int)mouse.x,
                        (unsigned int)mouse.y,
                        (unsigned char)toolbox->colourR,
                        (unsigned char)toolbox->colourG,
                        (unsigned char)toolbox->colourB,
                        (unsigned char)toolbox->colourA
                    }});
                }
            }

            break;

        case ToolboxTool::Fill:
            if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
            {
                if (auto cell = AnimManager::get()->getSelectedCell())
                {
                    auto mouseStart = posToCanvas(ImVec2(ImGui::GetMousePos().x - ImGui::GetMouseDragDelta(ImGuiMouseButton_Left).x, ImGui::GetMousePos().y - ImGui::GetMouseDragDelta(ImGuiMouseButton_Left).y), bottomLeft, topRight);

                    cell->fillPixels(mouseStart, mouse, toolbox->colourR, toolbox->colourG, toolbox->colourB, toolbox->colourA);
                }
            }

            break;

        default:
            break;
    }
}

ImVec2 CanvasManager::posToCanvas(ImVec2 pos, ImVec2 bottomLeft, ImVec2 topRight)
{
    pos.x = -((bottomLeft.x - pos.x) / (topRight.x - bottomLeft.x) * 960);
    pos.y = -((bottomLeft.y - pos.y) / (topRight.y - bottomLeft.y) * 540);

    return pos;
}