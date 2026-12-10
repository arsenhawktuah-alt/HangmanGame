#pragma once

#include "AlgoStatsForm.h"
#include "GameForm.h"
#include "RecordsForm.h"
#include "RulesForm.h"
#include "SettingsForm.h"
#include "UiTheme.h"

namespace HangmanApp {

public ref class MainMenuForm : public Form {
private:
    HangmanCore::GameEngine* engine_;
    TextBox^ txtPlayerName_;
    Label^ lblModeSummary_;
    Label^ lblStatsBar_;

    void InitializeComponent() {
        UiTheme::ApplyFormDefaults(this, engine_, L"Hangman — Algorithmic Word Challenge", 820, 600);

        // Hero Banner (760x180 exact aspect ratio -> zero distortion)
        PictureBox^ banner = gcnew PictureBox();
        banner->Location = Drawing::Point(30, 22);
        banner->Size = Drawing::Size(760, 180);
        banner->SizeMode = PictureBoxSizeMode::Zoom;
        banner->Image = UiTheme::LoadImageSafe(engine_, "resources\\banner.png");
        this->Controls->Add(banner);

        // Player Profile & Current Preset Card
        Panel^ profileCard = gcnew Panel();
        profileCard->Location = Drawing::Point(30, 218);
        profileCard->Size = Drawing::Size(760, 96);
        profileCard->BackColor = UiTheme::BgCard;
        this->Controls->Add(profileCard);

        Label^ lblName = gcnew Label();
        lblName->Text = L"PLAYER NAME";
        lblName->Location = Drawing::Point(24, 16);
        lblName->Size = Drawing::Size(160, 18);
        lblName->Font = gcnew Drawing::Font(L"Segoe UI", 8.2f, FontStyle::Bold);
        lblName->ForeColor = UiTheme::AccentSoft;
        profileCard->Controls->Add(lblName);

        txtPlayerName_ = gcnew TextBox();
        txtPlayerName_->Location = Drawing::Point(24, 38);
        txtPlayerName_->Size = Drawing::Size(260, 32);
        txtPlayerName_->MaxLength = 18;
        txtPlayerName_->Font = gcnew Drawing::Font(L"Segoe UI", 12.0f, FontStyle::Bold);
        txtPlayerName_->BackColor = UiTheme::BgDark;
        txtPlayerName_->ForeColor = UiTheme::TextPrimary;
        txtPlayerName_->BorderStyle = BorderStyle::FixedSingle;
        profileCard->Controls->Add(txtPlayerName_);

        Label^ lblPresetHdr = gcnew Label();
        lblPresetHdr->Text = L"ACTIVE CONFIGURATION";
        lblPresetHdr->Location = Drawing::Point(316, 16);
        lblPresetHdr->Size = Drawing::Size(416, 18);
        lblPresetHdr->Font = gcnew Drawing::Font(L"Segoe UI", 8.2f, FontStyle::Bold);
        lblPresetHdr->ForeColor = UiTheme::AccentSoft;
        profileCard->Controls->Add(lblPresetHdr);

        lblModeSummary_ = gcnew Label();
        lblModeSummary_->Location = Drawing::Point(316, 38);
        lblModeSummary_->Size = Drawing::Size(420, 34);
        lblModeSummary_->BackColor = UiTheme::BgDark;
        lblModeSummary_->ForeColor = UiTheme::TextPrimary;
        lblModeSummary_->Font = gcnew Drawing::Font(L"Segoe UI", 9.8f, FontStyle::Bold);
        lblModeSummary_->TextAlign = ContentAlignment::MiddleCenter;
        profileCard->Controls->Add(lblModeSummary_);

        // Lifetime stats strip loaded from data/stats.bin
        lblStatsBar_ = gcnew Label();
        lblStatsBar_->Location = Drawing::Point(30, 326);
        lblStatsBar_->Size = Drawing::Size(760, 34);
        lblStatsBar_->BackColor = UiTheme::BgCardAlt;
        lblStatsBar_->ForeColor = Color::FromArgb(203, 213, 225);
        lblStatsBar_->Font = gcnew Drawing::Font(L"Segoe UI", 9.3f, FontStyle::Regular);
        lblStatsBar_->TextAlign = ContentAlignment::MiddleCenter;
        this->Controls->Add(lblStatsBar_);

        // Primary CTA button
        Button^ btnNew = gcnew Button();
        btnNew->Text = L"New Game";
        btnNew->Location = Drawing::Point(190, 378);
        btnNew->Size = Drawing::Size(440, 54);
        UiTheme::StyleButton(btnNew, UiTheme::Primary, UiTheme::PrimaryHov, 14.0f, true);
        btnNew->Click += gcnew EventHandler(this, &MainMenuForm::OnNewGameClick);
        this->Controls->Add(btnNew);

        // 2x2 navigation button grid
        Button^ btnRecords = gcnew Button();
        btnRecords->Text = L"Records";
        btnRecords->Location = Drawing::Point(190, 444);
        btnRecords->Size = Drawing::Size(212, 44);
        UiTheme::StyleButton(btnRecords, UiTheme::BgCard, UiTheme::Success, 10.5f, true);
        btnRecords->Click += gcnew EventHandler(this, &MainMenuForm::OnRecordsClick);
        this->Controls->Add(btnRecords);

        Button^ btnRules = gcnew Button();
        btnRules->Text = L"Rules";
        btnRules->Location = Drawing::Point(418, 444);
        btnRules->Size = Drawing::Size(212, 44);
        UiTheme::StyleButton(btnRules, UiTheme::BgCard, Color::FromArgb(56, 189, 248), 10.5f, true);
        btnRules->Click += gcnew EventHandler(this, &MainMenuForm::OnRulesClick);
        this->Controls->Add(btnRules);

        Button^ btnSettings = gcnew Button();
        btnSettings->Text = L"Settings";
        btnSettings->Location = Drawing::Point(190, 498);
        btnSettings->Size = Drawing::Size(212, 44);
        UiTheme::StyleButton(btnSettings, UiTheme::BgCard, UiTheme::Warning, 10.5f, true);
        btnSettings->Click += gcnew EventHandler(this, &MainMenuForm::OnSettingsClick);
        this->Controls->Add(btnSettings);

        Button^ btnAlgo = gcnew Button();
        btnAlgo->Text = L"Algorithms Inspector";
        btnAlgo->Location = Drawing::Point(418, 498);
        btnAlgo->Size = Drawing::Size(212, 44);
        UiTheme::StyleButton(btnAlgo, UiTheme::BgCard, UiTheme::PrimaryHov, 10.2f, true);
        btnAlgo->Click += gcnew EventHandler(this, &MainMenuForm::OnAlgoClick);
        this->Controls->Add(btnAlgo);

        Button^ btnExit = gcnew Button();
        btnExit->Text = L"Exit";
        btnExit->Location = Drawing::Point(664, 498);
        btnExit->Size = Drawing::Size(126, 44);
        UiTheme::StyleButton(btnExit, Color::FromArgb(127, 29, 29), UiTheme::Danger, 10.2f, true);
        btnExit->Click += gcnew EventHandler(this, &MainMenuForm::OnExitClick);
        this->Controls->Add(btnExit);

        Label^ footer = gcnew Label();
        footer->Text = L"Algorithmization and Programming in C++  •  Project 2 (CSK-2)  •  Visual Studio C++/CLI Windows Forms";
        footer->Location = Drawing::Point(30, 560);
        footer->Size = Drawing::Size(760, 22);
        footer->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Regular);
        footer->ForeColor = UiTheme::TextMuted;
        footer->TextAlign = ContentAlignment::MiddleCenter;
        this->Controls->Add(footer);

        RefreshMenuSummary();
    }

    void OnNewGameClick(Object^ sender, EventArgs^ e) {
        std::string entered = HangmanCore::GameEngine::Trim(UiTheme::ToNative(txtPlayerName_->Text));
        if (entered.empty()) {
            MessageBox::Show(
                L"Please enter a player name before starting a new game.",
                L"Player Name Required", MessageBoxButtons::OK, MessageBoxIcon::Information);
            txtPlayerName_->Focus();
            return;
        }
        UiTheme::PlaySound(engine_, "click.wav");
        engine_->StartGame(entered);
        this->Hide();
        GameForm^ gameForm = gcnew GameForm(engine_);
        gameForm->ShowDialog(this);
        bool showRecords = gameForm->OpenRecordsOnClose;
        this->Show();
        RefreshMenuSummary();
        if (showRecords) {
            RecordsForm^ recForm = gcnew RecordsForm(engine_);
            recForm->ShowDialog(this);
            RefreshMenuSummary();
        }
    }

    void OnRecordsClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        RecordsForm^ form = gcnew RecordsForm(engine_);
        form->ShowDialog(this);
        RefreshMenuSummary();
    }

    void OnRulesClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        RulesForm^ form = gcnew RulesForm(engine_);
        form->ShowDialog(this);
    }

    void OnSettingsClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        SettingsForm^ form = gcnew SettingsForm(engine_);
        form->ShowDialog(this);
        RefreshMenuSummary();
    }

    void OnAlgoClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        AlgoStatsForm^ form = gcnew AlgoStatsForm(engine_);
        form->ShowDialog(this);
    }

    void OnExitClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        auto ans = MessageBox::Show(L"Exit Hangman?", L"Confirm Exit", MessageBoxButtons::YesNo, MessageBoxIcon::Question);
        if (ans == System::Windows::Forms::DialogResult::Yes) {
            engine_->AppendLog("Application closed cleanly by user.");
            Application::Exit();
        }
    }

public:
    MainMenuForm(HangmanCore::GameEngine* engine) : engine_(engine) {
        InitializeComponent();
    }

    void RefreshMenuSummary() {
        const auto& s = engine_->GetSettings();
        int diffIdx = static_cast<int>(s.difficulty);
        txtPlayerName_->Text = UiTheme::ToManaged(s.defaultPlayerName);
        lblModeSummary_->Text = String::Format(
            System::Globalization::CultureInfo::InvariantCulture,
            L"{0}  |  Topic: {1}  |  {2} Lives  |  {3}  |  ×{4:0.0}",
            UiTheme::ToManaged(HangmanCore::GameEngine::DifficultyToString(s.difficulty)),
            UiTheme::ToManaged(s.category),
            HangmanCore::GameEngine::DIFFICULTY_MAX_ERRORS[diffIdx],
            s.timerEnabled ? String::Format(L"{0}s", HangmanCore::GameEngine::DIFFICULTY_TIME_LIMIT[diffIdx]) : L"No Timer",
            HangmanCore::GameEngine::DIFFICULTY_MULTIPLIER[diffIdx]);

        HangmanCore::BinaryStats bs = engine_->GetBinaryStats();
        lblStatsBar_->Text = String::Format(
            L"Games Played: {0}     •     Wins: {1}     •     Best Score: {2} pts     •     Word Bank: {3} terms ({4} in current filter)",
            bs.totalGames, bs.totalWins, bs.bestScore, engine_->GetWordBankSize(), engine_->GetWordCountForSettings());
    }
};

} // namespace HangmanApp
