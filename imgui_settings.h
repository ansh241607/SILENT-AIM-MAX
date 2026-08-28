#pragma once
#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui_internal.h"
#include "imgui.h"
#include <string>
#include <vector>

namespace font
{
	inline ImFont* icomoon = nullptr;
	inline ImFont* DARK = nullptr;

	inline ImFont* primary_font = nullptr;
	inline ImFont* second_font = nullptr;
	inline ImFont* icon_font = nullptr;
	inline ImFont* tab_font = nullptr;

	inline ImFont* lexend_bold = nullptr;
	inline ImFont* lexend_regular = nullptr;
	inline ImFont* lexend_general_bold = nullptr;
	inline ImFont* lexend_general_bold2 = nullptr;

	inline ImFont* icomoon_widget = nullptr;
	inline ImFont* icomoon_widget2 = nullptr;
	inline ImFont* icon_font2 = nullptr;
	inline ImFont* Nevan = nullptr;
	inline ImFont* ContiB = nullptr;
	inline ImFont* ContiM = nullptr;
	inline ImColor main_color(255, 0, 0); //168,35,155


    inline ImFont* icomoon_logo = nullptr;
    inline ImFont* description_font = nullptr;
    inline ImFont* esp_font = nullptr;
    inline ImFont* regular_m = nullptr;
    inline ImFont* regular_l = nullptr;
    inline ImFont* icomoon_page = nullptr;
    inline ImFont* small_font = nullptr;
    inline ImFont* inter_semibold = nullptr;
    inline ImFont* s_inter_semibold = nullptr;
    inline ImFont* inter_medium = nullptr;
    inline ImFont* icon_notify = nullptr;


}
inline ImColor line_colorParticle(255, 255, 255, 200);

inline ImGuiWindow* main_window;
inline char search[64];
inline float anim_speed = 8.f;

extern float color_edit[4];
namespace c
{

	inline ImVec4 accent = ImColor(82, 107, 245, 255); // Cool Blue

	inline ImVec4 white = ImColor(255, 255, 255);

	namespace background
	{

		inline ImVec4 filling = ImColor(21, 21, 26);
		inline ImVec4 stroke = ImColor(35, 35, 35);
		//inline ImVec2 size = ImVec2(315, 485);

        inline ImVec2 size = ImVec2(630, 480);

		inline ImVec2 size2 = ImVec2(335, 425);

		inline float rounding = 8;

	}

	namespace elements
	{
		inline ImVec4 mark = ImColor(255, 255, 255);

		inline ImVec4 stroke = ImColor(40, 40, 40);
		inline ImVec4 background = ImColor(20, 20, 20);
		inline ImVec4 filled_circle = ImColor(25, 25, 25);
		inline ImVec4 circle = ImColor(35, 35, 35);
		inline ImVec4 background_widget = ImColor(26, 26, 33);
		

		inline ImVec4 text_active = ImColor(255, 255, 255);
		inline ImVec4 text_hov = ImColor(81, 92, 109);
		inline ImVec4 text = ImColor(255, 255, 255, 255/2);
		inline ImVec4 text1 = ImColor(200, 200, 200);

		inline float rounding = 4;
	}

	namespace child
	{

	}

	namespace tab
	{
		inline ImVec4 tab_active = ImColor(26, 26, 33);

		inline ImVec4 border = ImColor(14, 14, 14);
	}

}

inline ImColor text_color[2] = { ImColor(255, 255, 255, 255), ImColor(255, 255, 255, 150) };

inline ImColor GetColorWithAlpha(ImColor color, float alpha)
{
	return ImColor(color.Value.x, color.Value.y, color.Value.z, alpha);
}

inline ImVec2 center_text(ImVec2 min, ImVec2 max, const char* text)
{
	return min + (max - min) / 2 - ImGui::CalcTextSize(text) / 2;
}

struct Notification
{
    std::string message, information;
    ImColor color;
    ImRect bb;
    ImVec2 offset = ImVec2(400, 0);    
    ImVec2 target_offset = ImVec2(400, 0);
    float timer = 0;
    float shrink_progress = 1.0f;

    float y_position = 0;            
    float target_y_position = 0;     
};


class NotificationSystem
{
private:
    std::vector<Notification> notifications;

public:
    void AddNotification(std::string message, std::string information, ImColor color)
    {
        Notification notif;
        notif.message = message;
        notif.information = information;
        notif.color = color;
        notif.timer = 0;
        notif.offset = ImVec2(400, 0);
        notif.target_offset = ImVec2(400, 0);
        notif.shrink_progress = 1.0f;
        notifications.push_back(notif);
    }

    void DrawNotifications()
    {
        float spacing = 50.0f;
        float screenY = ImGui::GetWindowPos().y + ImGui::GetWindowSize().y;
        float startX = ImGui::GetWindowPos().x + ImGui::GetWindowSize().x - 260;

        float baseY = screenY - 60;      
        for (int i = notifications.size() - 1; i >= 0; --i)
        {
            Notification& notif = notifications[i];
            notif.target_y_position = baseY;
            baseY -= spacing;
        }

        for (int i = 0; i < notifications.size(); )
        {
            Notification& notif = notifications[i];
            notif.timer += ImGui::GetIO().DeltaTime * 10.f;

            notif.target_offset = notif.timer > 30.f ? ImVec2(400.f, 0.f) : ImVec2(0.f, 0.f);
            notif.offset = ImLerp(notif.offset, notif.target_offset, ImGui::GetIO().DeltaTime * 10.f);

            notif.y_position = ImLerp(notif.y_position, notif.target_y_position, ImGui::GetIO().DeltaTime * 10.f);

            notif.bb = ImRect(
                ImVec2(startX + notif.offset.x, notif.y_position),
                ImVec2(startX + 240 + notif.offset.x, notif.y_position + 42)
            );

            ImGui::GetForegroundDrawList()->AddRectFilled(notif.bb.Min, notif.bb.Max, ImColor(10, 10, 10, 220), 2);

            ImGui::GetForegroundDrawList()->AddText(notif.bb.Min + ImVec2(10.f, 4.f), ImGui::GetColorU32(c::accent), notif.message.c_str());
            ImGui::PushFont(font::lexend_regular);
            ImGui::GetForegroundDrawList()->AddText(notif.bb.Min + ImVec2(10.f, 22.f), text_color[1], notif.information.c_str());
            ImGui::PopFont();

            notif.shrink_progress = fmax(notif.shrink_progress - ImGui::GetIO().DeltaTime * 0.35f, 0.0f);
            float shrink_width = notif.bb.GetWidth() * notif.shrink_progress;
            ImRect shrink_rect(notif.bb.Min + ImVec2(0.f, 39.f), notif.bb.Min + ImVec2(shrink_width, 42.f));
            ImGui::GetForegroundDrawList()->AddRectFilled(shrink_rect.Min, shrink_rect.Max, ImGui::GetColorU32(c::accent));
            ImGui::GetForegroundDrawList()->AddShadowRect(shrink_rect.Min, shrink_rect.Max, ImGui::GetColorU32(c::accent), 30.f, ImVec2(0, 0), 0, 0.f);

            if (notif.timer > 35.f && notif.offset.x >= 399.f)
            {
                notifications.erase(notifications.begin() + i);
                continue;
            }

            ++i;
        }
    }
};


inline NotificationSystem notificationSystem;

