#pragma once

#include "GameEngine.h"

#include <string>

namespace HangmanApp {

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::IO;
using namespace System::Media;
using namespace System::Text;
using namespace System::Windows::Forms;

public ref class UiTheme abstract sealed {
public:
    static property Color BgDark      { Color get() { return Color::FromArgb(15, 23, 42); } }
    static property Color BgCard      { Color get() { return Color::FromArgb(30, 41, 59); } }
    static property Color BgCardAlt   { Color get() { return Color::FromArgb(23, 33, 52); } }
    static property Color BorderMuted { Color get() { return Color::FromArgb(51, 65, 85); } }
    static property Color Primary     { Color get() { return Color::FromArgb(79, 70, 229); } }
    static property Color PrimaryHov  { Color get() { return Color::FromArgb(99, 102, 241); } }
    static property Color Success     { Color get() { return Color::FromArgb(16, 185, 129); } }
    static property Color Warning     { Color get() { return Color::FromArgb(217, 119, 6); } }
    static property Color Danger      { Color get() { return Color::FromArgb(220, 38, 38); } }
    static property Color KeyDefault  { Color get() { return Color::FromArgb(51, 65, 85); } }
    static property Color KeyHit      { Color get() { return Color::FromArgb(16, 185, 129); } }
    static property Color KeyMiss     { Color get() { return Color::FromArgb(215, 82, 82); } }
    static property Color TextPrimary { Color get() { return Color::FromArgb(248, 250, 252); } }
    static property Color TextMuted   { Color get() { return Color::FromArgb(148, 163, 184); } }
    static property Color AccentSoft  { Color get() { return Color::FromArgb(165, 180, 252); } }

    static String^ ToManaged(const std::string& text) {
        if (text.empty()) {
            return String::Empty;
        }
        int len = static_cast<int>(text.size());
        array<Byte>^ bytes = gcnew array<Byte>(len);
        for (int i = 0; i < len; ++i) {
            bytes[i] = static_cast<Byte>(static_cast<unsigned char>(text[static_cast<std::size_t>(i)]));
        }
        return Encoding::UTF8->GetString(bytes);
    }

    static std::string ToNative(String^ text) {
        if (String::IsNullOrEmpty(text)) {
            return "";
        }
        array<Byte>^ bytes = Encoding::UTF8->GetBytes(text);
        std::string out(static_cast<std::size_t>(bytes->Length), '\0');
        for (int i = 0; i < bytes->Length; ++i) {
            out[static_cast<std::size_t>(i)] = static_cast<char>(bytes[i]);
        }
        return out;
    }

    static void StyleButton(Button^ btn, Color back, Color border, float fontSize, bool bold) {
        btn->FlatStyle = FlatStyle::Flat;
        btn->BackColor = back;
        btn->ForeColor = TextPrimary;
        btn->FlatAppearance->BorderColor = border;
        btn->FlatAppearance->BorderSize = 1;
        btn->FlatAppearance->MouseOverBackColor = ControlPaint::Light(back, 0.14f);
        btn->FlatAppearance->MouseDownBackColor = ControlPaint::Dark(back, 0.08f);
        btn->Cursor = Cursors::Hand;
        btn->Font = gcnew Font(L"Segoe UI", fontSize, bold ? FontStyle::Bold : FontStyle::Regular);
        btn->UseVisualStyleBackColor = false;
    }

    static Image^ LoadImageSafe(HangmanCore::GameEngine* engine, const std::string& relPath) {
        if (engine == nullptr) return nullptr;
        try {
            String^ full = ToManaged(engine->ResolvePath(relPath));
            if (File::Exists(full)) {
                array<Byte>^ raw = File::ReadAllBytes(full);
                MemoryStream^ ms = gcnew MemoryStream(raw);
                return Image::FromStream(ms);
            }
        } catch (...) {
        }
        return nullptr;
    }

    static void ApplyFormDefaults(Form^ form, HangmanCore::GameEngine* engine, String^ title, int width, int height) {
        form->Text = title;
        form->ClientSize = Size(width, height);
        form->BackColor = BgDark;
        form->ForeColor = TextPrimary;
        form->Font = gcnew Font(L"Segoe UI", 10.0f, FontStyle::Regular);
        form->FormBorderStyle = FormBorderStyle::FixedSingle;
        form->MaximizeBox = false;
        form->StartPosition = FormStartPosition::CenterScreen;
        try {
            Image^ img = LoadImageSafe(engine, "resources\\app_icon.png");
            if (img != nullptr) {
                Bitmap^ bmp = gcnew Bitmap(img);
                form->Icon = Icon::FromHandle(bmp->GetHicon());
                delete img;
            }
        } catch (...) {
        }
    }

    static void PlaySound(HangmanCore::GameEngine* engine, const std::string& wavFile) {
        if (engine == nullptr || !engine->GetSettings().soundEnabled) {
            return;
        }
        try {
            String^ full = ToManaged(engine->ResolvePath("resources\\" + wavFile));
            if (File::Exists(full)) {
                SoundPlayer^ player = gcnew SoundPlayer(full);
                player->Play();
            }
        } catch (...) {
        }
    }

    static GraphicsPath^ CreateRoundedRect(float x, float y, float w, float h, float r) {
        GraphicsPath^ path = gcnew GraphicsPath();
        float d = r * 2.0f;
        path->AddArc(x, y, d, d, 180.0f, 90.0f);
        path->AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
        path->AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
        path->AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
        path->CloseFigure();
        return path;
    }
};

} // namespace HangmanApp
