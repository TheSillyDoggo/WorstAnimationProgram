#include "TimelineWindow.hpp"
#include <AnimManager.hpp>
#include <fmt/format.h>

TimelineWindow* TimelineWindow::create()
{
    auto pRet = new TimelineWindow();
    pRet->setTitle("Timeline");
    return pRet;
}

void TimelineWindow::onDraw()
{
    auto man = AnimManager::get();

    if (ImGui::Button("Create New Layer"))
    {
        man->selectLayer(man->addLayer());
    }

    ImGui::SameLine();

    auto count = man->getMaxFrames();

    for (size_t i = 0; i < count; i++)
    {
        ImGui::SetCursorPosX(8 + 130 + ((35 + 8) * i) + 35 / 2);

        if (man->getCurrentFrame() == i)
            ImGui::TextColored(ImVec4(1, 0, 0, 1), "%s", fmt::format("{:02}", i + 1).c_str());
        else
            ImGui::Text("%s", fmt::format("{:02}", i + 1).c_str());

        if (i != count - 1)
        {
            ImGui::SameLine();
        }
    }
    
    int x = 0;
    for (auto layer : man->getLayers())
    {
        bool v = false;
        if (layer == man->getSelectedLayer())
        {
            v = true;
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(255 / 255.0f, 150 / 255.0f, 250 / 255.0f, 102 / 255.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(255 / 255.0f, 150 / 255.0f, 250 / 255.0f, 255 / 255.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(255 / 255.0f, 135 / 255.0f, 250 / 255.0f, 255 / 255.0f));
        }

        if (ImGui::Button(fmt::format("[{:02}]", x).c_str(), ImVec2(130, 35)))
        {
            man->selectLayer(layer);
        }

        if (v)
            ImGui::PopStyleColor(3);

        ImGui::SameLine();

        for (size_t i = 0; i < count; i++)
        {
            ImGui::PushID(fmt::format("x{}i{}", x, i).c_str());

            if (layer->hasCell(i))
            {
                bool v = false;
                if (layer->getCell(i) == man->getSelectedCell())
                {
                    v = true;
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(255 / 255.0f, 150 / 255.0f, 250 / 255.0f, 102 / 255.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(255 / 255.0f, 150 / 255.0f, 250 / 255.0f, 255 / 255.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(255 / 255.0f, 135 / 255.0f, 250 / 255.0f, 255 / 255.0f));
                }

                if (ImGui::Button("", ImVec2(35, 35)))
                {
                    man->selectCell(layer->getCell(i));
                }

                if (v)
                    ImGui::PopStyleColor(3);
            }
            else
            {
                if (ImGui::InvisibleButton("", ImVec2(35, 35)))
                {
                    man->selectCell(layer->addCell(i));
                }
            }

            if (i != count - 1)
            {
                ImGui::SameLine();
            }

            ImGui::PopID();
        }

        x++;
    }
}