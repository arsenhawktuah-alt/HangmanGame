#pragma once

#include "UiTheme.h"

namespace HangmanApp {

public ref class SettingsForm : public Form {
private:
    HangmanCore::GameEngine* engine_;
    TextBox^ txtPlayer_;
    ComboBox^ cmbDifficulty_;
    ComboBox^ cmbCategory_;
    CheckBox^ chkSound_;
    CheckBox^ chkTimer_;
    Label^ lblPreview_;

    void UpdatePreview(Object^ sender, EventArgs^ e) {
        int idx = cmbDifficulty_->SelectedIndex;
        if (idx < 0 || idx > 2) idx = 1;
        int lives = HangmanCore::GameEngine::DIFFICULTY_MAX_ERRORS[idx];
        int timeLim = HangmanCore::GameEngine::DIFFICULTY_TIME_LIMIT[idx];
        double mult = HangmanCore::GameEngine::DIFFICULTY_MULTIPLIER[idx];
        String^ timerText = chkTimer_->Checked ? String::Format(L"{0}s countdown", timeLim) : L"Timer disabled";
        lblPreview_->Text = String::Format(
            System::Globalization::CultureInfo::InvariantCulture,
            L"Active preset: {0} lives  |  {1}  |  Score multiplier ×{2:0.0}  |  Topic: {3}",
            lives, timerText, mult, cmbCategory_->SelectedItem);
    }

    void InitializeComponent() {
        UiTheme::ApplyFormDefaults(this, engine_, L"Hangman — Settings", 560, 470);

        Label^ title = gcnew Label();
        title->Text = L"GAME SETTINGS";
        title->Location = Drawing::Point(32, 22);
        title->Size = Drawing::Size(496, 36);
        title->Font = gcnew Drawing::Font(L"Segoe UI", 18.0f, FontStyle::Bold);
        this->Controls->Add(title);

        Label^ sub = gcnew Label();
        sub->Text = L"Preferences are automatically persisted to data/settings.txt.";
        sub->Location = Drawing::Point(34, 58);
        sub->Size = Drawing::Size(490, 20);
        sub->ForeColor = UiTheme::TextMuted;
        this->Controls->Add(sub);

        Panel^ card = gcnew Panel();
        card->Location = Drawing::Point(32, 94);
        card->Size = Drawing::Size(496, 286);
        card->BackColor = UiTheme::BgCard;
        this->Controls->Add(card);

        // Player name
        Label^ l1 = gcnew Label();
        l1->Text = L"Default Player Name:";
        l1->Location = Drawing::Point(24, 24);
        l1->Size = Drawing::Size(190, 26);
        l1->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        card->Controls->Add(l1);

        txtPlayer_ = gcnew TextBox();
        txtPlayer_->Location = Drawing::Point(220, 22);
        txtPlayer_->Size = Drawing::Size(250, 28);
        txtPlayer_->MaxLength = 18;
        txtPlayer_->BackColor = UiTheme::BgDark;
        txtPlayer_->ForeColor = UiTheme::TextPrimary;
        txtPlayer_->BorderStyle = BorderStyle::FixedSingle;
        card->Controls->Add(txtPlayer_);

        // Difficulty
        Label^ l2 = gcnew Label();
        l2->Text = L"Difficulty Level:";
        l2->Location = Drawing::Point(24, 72);
        l2->Size = Drawing::Size(190, 26);
        l2->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        card->Controls->Add(l2);

        cmbDifficulty_ = gcnew ComboBox();
        cmbDifficulty_->Location = Drawing::Point(220, 70);
        cmbDifficulty_->Size = Drawing::Size(250, 28);
        cmbDifficulty_->DropDownStyle = ComboBoxStyle::DropDownList;
        cmbDifficulty_->BackColor = UiTheme::BgDark;
        cmbDifficulty_->ForeColor = UiTheme::TextPrimary;
        cmbDifficulty_->FlatStyle = FlatStyle::Flat;
        cmbDifficulty_->Items->Add(L"Easy (8 lives, 150s, ×1.0)");
        cmbDifficulty_->Items->Add(L"Medium (6 lives, 120s, ×1.5)");
        cmbDifficulty_->Items->Add(L"Hard (5 lives, 90s, ×2.0)");
        cmbDifficulty_->SelectedIndexChanged += gcnew EventHandler(this, &SettingsForm::UpdatePreview);
        card->Controls->Add(cmbDifficulty_);

        // Category
        Label^ l3 = gcnew Label();
        l3->Text = L"Word Category:";
        l3->Location = Drawing::Point(24, 120);
        l3->Size = Drawing::Size(190, 26);
        l3->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        card->Controls->Add(l3);

        cmbCategory_ = gcnew ComboBox();
        cmbCategory_->Location = Drawing::Point(220, 118);
        cmbCategory_->Size = Drawing::Size(250, 28);
        cmbCategory_->DropDownStyle = ComboBoxStyle::DropDownList;
        cmbCategory_->BackColor = UiTheme::BgDark;
        cmbCategory_->ForeColor = UiTheme::TextPrimary;
        cmbCategory_->FlatStyle = FlatStyle::Flat;
        std::vector<std::string> cats = engine_->GetCategories();
        for (const std::string& c : cats) {
            cmbCategory_->Items->Add(UiTheme::ToManaged(c));
        }
        cmbCategory_->SelectedIndexChanged += gcnew EventHandler(this, &SettingsForm::UpdatePreview);
        card->Controls->Add(cmbCategory_);

        // Checkboxes
        chkSound_ = gcnew CheckBox();
        chkSound_->Text = L"Enable WAV sound effects (hits, misses, hints, victory/defeat)";
        chkSound_->Location = Drawing::Point(24, 168);
        chkSound_->Size = Drawing::Size(446, 26);
        chkSound_->ForeColor = UiTheme::TextPrimary;
        card->Controls->Add(chkSound_);

        chkTimer_ = gcnew CheckBox();
        chkTimer_->Text = L"Enable countdown round timer (awards bonus speed points)";
        chkTimer_->Location = Drawing::Point(24, 200);
        chkTimer_->Size = Drawing::Size(446, 26);
        chkTimer_->ForeColor = UiTheme::TextPrimary;
        chkTimer_->CheckedChanged += gcnew EventHandler(this, &SettingsForm::UpdatePreview);
        card->Controls->Add(chkTimer_);

        lblPreview_ = gcnew Label();
        lblPreview_->Location = Drawing::Point(24, 240);
        lblPreview_->Size = Drawing::Size(448, 30);
        lblPreview_->BackColor = UiTheme::BgDark;
        lblPreview_->ForeColor = UiTheme::AccentSoft;
        lblPreview_->Font = gcnew Drawing::Font(L"Segoe UI", 8.8f, FontStyle::Bold);
        lblPreview_->TextAlign = ContentAlignment::MiddleCenter;
        card->Controls->Add(lblPreview_);

        // Buttons
        Button^ btnSave = gcnew Button();
        btnSave->Text = L"Save Settings";
        btnSave->Location = Drawing::Point(32, 402);
        btnSave->Size = Drawing::Size(165, 42);
        UiTheme::StyleButton(btnSave, UiTheme::Success, Color::FromArgb(52, 211, 153), 10.0f, true);
        btnSave->Click += gcnew EventHandler(this, &SettingsForm::OnSaveClick);
        this->Controls->Add(btnSave);

        Button^ btnReset = gcnew Button();
        btnReset->Text = L"Reset Defaults";
        btnReset->Location = Drawing::Point(211, 402);
        btnReset->Size = Drawing::Size(150, 42);
        UiTheme::StyleButton(btnReset, UiTheme::KeyDefault, UiTheme::BorderMuted, 10.0f, false);
        btnReset->Click += gcnew EventHandler(this, &SettingsForm::OnResetClick);
        this->Controls->Add(btnReset);

        Button^ btnCancel = gcnew Button();
        btnCancel->Text = L"Cancel";
        btnCancel->Location = Drawing::Point(376, 402);
        btnCancel->Size = Drawing::Size(152, 42);
        UiTheme::StyleButton(btnCancel, UiTheme::BgCard, UiTheme::BorderMuted, 10.0f, false);
        btnCancel->Click += gcnew EventHandler(this, &SettingsForm::OnCancelClick);
        this->Controls->Add(btnCancel);

        LoadFromEngine();
    }

    void LoadFromEngine() {
        const HangmanCore::GameSettings& s = engine_->GetSettings();
        txtPlayer_->Text = UiTheme::ToManaged(s.defaultPlayerName);
        cmbDifficulty_->SelectedIndex = static_cast<int>(s.difficulty);
        int catIdx = cmbCategory_->FindStringExact(UiTheme::ToManaged(s.category));
        cmbCategory_->SelectedIndex = (catIdx >= 0) ? catIdx : 0;
        chkSound_->Checked = s.soundEnabled;
        chkTimer_->Checked = s.timerEnabled;
        UpdatePreview(nullptr, nullptr);
    }

    void OnSaveClick(Object^ sender, EventArgs^ e) {
        HangmanCore::GameSettings updated;
        updated.defaultPlayerName = HangmanCore::GameEngine::SanitizeCsvField(UiTheme::ToNative(txtPlayer_->Text));
        int d = cmbDifficulty_->SelectedIndex;
        updated.difficulty = static_cast<HangmanCore::Difficulty>((d >= 0 && d <= 2) ? d : 1);
        updated.category = UiTheme::ToNative(cmbCategory_->SelectedItem->ToString());
        updated.soundEnabled = chkSound_->Checked;
        updated.timerEnabled = chkTimer_->Checked;
        engine_->SaveSettings(updated);
        UiTheme::PlaySound(engine_, "click.wav");
        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    void OnResetClick(Object^ sender, EventArgs^ e) {
        txtPlayer_->Text = L"Player1";
        cmbDifficulty_->SelectedIndex = 1;
        cmbCategory_->SelectedIndex = 0;
        chkSound_->Checked = true;
        chkTimer_->Checked = true;
        UpdatePreview(nullptr, nullptr);
        UiTheme::PlaySound(engine_, "click.wav");
    }

    void OnCancelClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        this->Close();
    }

public:
    SettingsForm(HangmanCore::GameEngine* engine) : engine_(engine) {
        InitializeComponent();
    }
};

} // namespace HangmanApp
