#include "editor_ui.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <string>
#include <vector>

static bool g_layoutBuilt = false;
static int g_mode = 0;
static int g_selected = 0;

static std::vector<std::string> g_nodes = {
    "Node2D",
    "Sprite2D",
    "Camera2D"
};

static ImGuiTextBuffer g_log;
static char g_console[256] = "";

static void Log(const char* msg)
{
    g_log.appendf("%s\n", msg);
}

void EditorUI_Init()
{
    ImGuiStyle& s = ImGui::GetStyle();

    ImGui::StyleColorsDark();

    s.WindowRounding = 8;
    s.FrameRounding = 6;
    s.TabRounding = 6;

    s.WindowPadding = ImVec2(10, 10);
    s.FramePadding = ImVec2(12, 8);
    s.ItemSpacing = ImVec2(10, 8);

    s.ScrollbarSize = 22;
    s.GrabMinSize = 22;

    s.WindowMenuButtonPosition = ImGuiDir_None;

    ImVec4* c = s.Colors;

    c[ImGuiCol_WindowBg] = ImVec4(0.13f, 0.14f, 0.15f, 1);
    c[ImGuiCol_ChildBg] = ImVec4(0.09f, 0.10f, 0.11f, 1);
    c[ImGuiCol_FrameBg] = ImVec4(0.09f, 0.10f, 0.11f, 1);
    c[ImGuiCol_Button] = ImVec4(0.18f, 0.19f, 0.21f, 1);
    c[ImGuiCol_Tab] = ImVec4(0.09f, 0.10f, 0.11f, 1);

    c[ImGuiCol_TabSelected] =
        ImVec4(0.13f, 0.14f, 0.15f, 1);
}

// Üst çubuk
static void TopBar(float h)
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x, h));

    ImGuiWindowFlags f =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoDocking |
        ImGuiWindowFlags_NoSavedSettings;

    ImGui::Begin("##topbar", nullptr, f);

    if (ImGui::Button("≡ Ana Menü"))
        Log("Ana Menü");

    const char* modes[] = {
        "2B", "3B", "Betik", "Oyun"
    };

    float total = 0;

    for (auto m : modes)
        total += ImGui::CalcTextSize(m).x + 40;

    ImGui::SameLine(
        ImGui::GetWindowWidth() * 0.5f - total * 0.5f
    );

    for (int i = 0; i < 4; i++)
    {
        bool sel = (g_mode == i);

        if (sel)
            ImGui::PushStyleColor(
                ImGuiCol_Text,
                ImVec4(0.29f, 0.55f, 0.97f, 1)
            );

        if (ImGui::Button(modes[i]))
        {
            g_mode = i;
            Log(modes[i]);
        }

        if (sel)
            ImGui::PopStyleColor();

        ImGui::SameLine();
    }

    ImGui::SameLine(ImGui::GetWindowWidth() - 260);

    if (ImGui::Button("▶"))
        Log("Oynat");

    ImGui::SameLine();

    if (ImGui::Button("II"))
        Log("Duraklat");

    ImGui::SameLine();

    if (ImGui::Button("■"))
        Log("Durdur");

    ImGui::End();
}

// Panel yerleşimi
static void BuildLayout(ImGuiID id, ImVec2 size)
{
    ImGui::DockBuilderRemoveNode(id);

    ImGui::DockBuilderAddNode(
        id,
        ImGuiDockNodeFlags_DockSpace
    );

    ImGui::DockBuilderSetNodeSize(id, size);

    ImGuiID center = id;
    ImGuiID left, right, bottom, leftBottom;

    left = ImGui::DockBuilderSplitNode(
        center, ImGuiDir_Left, 0.22f, nullptr, &center
    );

    right = ImGui::DockBuilderSplitNode(
        center, ImGuiDir_Right, 0.26f, nullptr, &center
    );

    bottom = ImGui::DockBuilderSplitNode(
        center, ImGuiDir_Down, 0.28f, nullptr, &center
    );

    leftBottom = ImGui::DockBuilderSplitNode(
        left, ImGuiDir_Down, 0.5f, nullptr, &left
    );

    ImGui::DockBuilderDockWindow("Sahne", left);
    ImGui::DockBuilderDockWindow("İçe Aktar", left);
    ImGui::DockBuilderDockWindow("DosyaSistemi", leftBottom);
    ImGui::DockBuilderDockWindow("Geçmiş", leftBottom);
    ImGui::DockBuilderDockWindow("Viewport", center);
    ImGui::DockBuilderDockWindow("Denetleyici", right);
    ImGui::DockBuilderDockWindow("Çıktı", bottom);
    ImGui::DockBuilderDockWindow("Hatalar", bottom);
    ImGui::DockBuilderDockWindow("Değerlendirici", bottom);
    ImGui::DockBuilderDockWindow("Konsol", bottom);

    ImGui::DockBuilderFinish(id);
}

// Sahne paneli
static void ScenePanel()
{
    ImGui::Begin("Sahne");

    if (ImGui::Button("+"))
    {
        g_nodes.push_back("YeniDüğüm");
        Log("Düğüm eklendi");
    }

    ImGui::SameLine();

    static char filt[64] = "";

    ImGui::SetNextItemWidth(-1);

    ImGui::InputTextWithHint(
        "##f",
        "Düğümleri Filtrele",
        filt,
        sizeof(filt)
    );

    for (int i = 0; i < (int)g_nodes.size(); i++)
    {
        if (ImGui::Selectable(
            g_nodes[i].c_str(),
            g_selected == i
        ))
        {
            g_selected = i;
        }
    }

    ImGui::End();

    ImGui::Begin("İçe Aktar");
    ImGui::TextDisabled("İçe aktarma ayarları");
    ImGui::End();
}

// Dosya paneli
static void FilePanel()
{
    ImGui::Begin("DosyaSistemi");

    static char path[128] = "res://";

    ImGui::SetNextItemWidth(-1);
    ImGui::InputText("##p", path, sizeof(path));

    if (ImGui::TreeNodeEx(
        "res://",
        ImGuiTreeNodeFlags_DefaultOpen
    ))
    {
        for (auto f : {
            "icon.svg",
            "main.scn",
            "project.cfg"
        })
        {
            ImGui::Selectable(f);
        }

        ImGui::TreePop();
    }

    ImGui::End();

    ImGui::Begin("Geçmiş");
    ImGui::TextDisabled("Geçmiş boş");
    ImGui::End();
}

// Viewport paneli
static void ViewportPanel()
{
    ImGui::Begin("Viewport");

    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 sz = ImGui::GetContentRegionAvail();

    ImDrawList* dl = ImGui::GetWindowDrawList();

    dl->AddRectFilled(
        p,
        ImVec2(p.x + sz.x, p.y + sz.y),
        IM_COL32(42, 38, 34, 255)
    );

    for (float x = 0; x < sz.x; x += 48)
    {
        dl->AddLine(
            ImVec2(p.x + x, p.y),
            ImVec2(p.x + x, p.y + sz.y),
            IM_COL32(255, 255, 255, 15)
        );
    }

    for (float y = 0; y < sz.y; y += 48)
    {
        dl->AddLine(
            ImVec2(p.x, p.y + y),
            ImVec2(p.x + sz.x, p.y + y),
            IM_COL32(255, 255, 255, 15)
        );
    }

    ImVec2 c(
        p.x + sz.x / 2,
        p.y + sz.y / 2
    );

    dl->AddLine(
        ImVec2(p.x, c.y),
        ImVec2(p.x + sz.x, c.y),
        IM_COL32(224, 64, 80, 255),
        2
    );

    dl->AddLine(
        ImVec2(c.x, p.y),
        ImVec2(c.x, p.y + sz.y),
        IM_COL32(128, 192, 32, 255),
        2
    );

    dl->AddCircleFilled(
        ImVec2(p.x + 100, p.y + sz.y - 90),
        60,
        IM_COL32(255, 255, 255, 25)
    );

    dl->AddCircleFilled(
        ImVec2(p.x + sz.x - 100, p.y + sz.y - 90),
        60,
        IM_COL32(255, 255, 255, 25)
    );

    ImGui::SetCursorScreenPos(
        ImVec2(p.x + 8, p.y + 8)
    );

    for (auto t : {
        "Seç",
        "Taşı",
        "Döndür",
        "Ölçekle"
    })
    {
        if (ImGui::Button(t))
            Log(t);

        ImGui::SameLine();
    }

    ImGui::End();
}

// Denetleyici paneli
static void InspectorPanel()
{
    ImGui::Begin("Denetleyici");

    if (!g_nodes.empty())
    {
        g_selected = (int)g_nodes.size() > g_selected
            ? g_selected
            : 0;

        ImGui::Text(
            "%s",
            g_nodes[g_selected].c_str()
        );
    }

    static char filt[64] = "";

    ImGui::SetNextItemWidth(-1);

    ImGui::InputTextWithHint(
        "##pf",
        "Özellikleri Filtrele",
        filt,
        sizeof(filt)
    );

    static float pos[2] = {0, 0};
    static float scale[2] = {1, 1};
    static float rot = 0;
    static bool vis = true;

    ImGui::DragFloat2("Position", pos);
    ImGui::DragFloat("Rotation", &rot);
    ImGui::DragFloat2("Scale", scale, 0.01f);
    ImGui::Checkbox("Visible", &vis);

    ImGui::End();
}

// Alt paneller
static void BottomPanels()
{
    ImGui::Begin("Çıktı");

    ImGui::TextUnformatted(
        g_log.begin(),
        g_log.end()
    );

    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
        ImGui::SetScrollHereY(1.0f);

    ImGui::End();

    ImGui::Begin("Hatalar");
    ImGui::TextDisabled("Hata yok");
    ImGui::End();

    ImGui::Begin("Değerlendirici");
    ImGui::TextDisabled("Boş");
    ImGui::End();

    ImGui::Begin("Konsol");

    ImGui::SetNextItemWidth(-1);

    if (ImGui::InputText(
        "##c",
        g_console,
        sizeof(g_console),
        ImGuiInputTextFlags_EnterReturnsTrue
    ))
    {
        Log(g_console);
        g_console[0] = 0;
    }

    ImGui::End();
}

// Ana çizim fonksiyonu
void EditorUI_Draw()
{
    const float topH = 70;

    TopBar(topH);

    const ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(
        ImVec2(vp->WorkPos.x, vp->WorkPos.y + topH)
    );

    ImVec2 size(
        vp->WorkSize.x,
        vp->WorkSize.y - topH
    );

    ImGui::SetNextWindowSize(size);

    ImGuiWindowFlags f =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_NoDocking |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBackground;

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowPadding,
        ImVec2(0, 0)
    );

    ImGui::Begin("##dockhost", nullptr, f);

    ImGui::PopStyleVar();

    ImGuiID id = ImGui::GetID("MotorDock");

    if (!g_layoutBuilt)
    {
        BuildLayout(id, size);
        g_layoutBuilt = true;
    }

    ImGui::DockSpace(id);

    ImGui::End();

    ScenePanel();
    FilePanel();
    ViewportPanel();
    InspectorPanel();
    BottomPanels();
}
