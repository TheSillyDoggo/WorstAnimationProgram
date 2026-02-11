#include "ToolboxWindow.hpp"

ToolboxWindow* ToolboxWindow::create()
{
    auto pRet = new ToolboxWindow();
    pRet->setTitle("Toolbox");
    instance = pRet;
    return pRet;
}

ToolboxWindow* ToolboxWindow::get()
{
    return instance;
}

void ToolboxWindow::onDraw()
{
    drawForTool(ToolboxTool::None, "None");
    drawForTool(ToolboxTool::Brush, "Brush");
    drawForTool(ToolboxTool::Pencil, "Pencil");
    drawForTool(ToolboxTool::Rubber, "Rubber");
    drawForTool(ToolboxTool::Fill, "Fill");

    // ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 8 - 40);

    ImVec4 currentColor = ImVec4(colourR / 255.0f, colourG / 255.0f, colourB / 255.0f, colourA / 255.0f);

    if (ImGui::ColorEdit4("ToolboxColour", (float*)&currentColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
    {
        colourR = currentColor.x * 255.0f;
        colourG = currentColor.y * 255.0f;
        colourB = currentColor.z * 255.0f;
        colourA = currentColor.w * 255.0f;
    }

    ImGui::InputInt("", &thickness, 1, 1);
}

ToolboxTool ToolboxWindow::getTool()
{
    return tool;
}

void ToolboxWindow::setTool(ToolboxTool tool)
{
    this->tool = tool;
}

void ToolboxWindow::drawForTool(ToolboxTool tool, std::string text)
{
    bool v = false;
    if (tool == getTool())
    {
        v = true;
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(255 / 255.0f, 150 / 255.0f, 250 / 255.0f, 102 / 255.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(255 / 255.0f, 150 / 255.0f, 250 / 255.0f, 255 / 255.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(255 / 255.0f, 135 / 255.0f, 250 / 255.0f, 255 / 255.0f));
    }

    if (ImGui::Button(text.c_str(), ImVec2(40, 40)))
        setTool(tool);

    if (v)
        ImGui::PopStyleColor(3);
}