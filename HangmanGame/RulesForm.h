#pragma once

#include "UiTheme.h"

namespace HangmanApp {

public ref class RulesForm : public Form {
private:
    HangmanCore::GameEngine* engine_;

    Panel^ MakeCard(int x, int y, int w, int h, String^ heading, String^ body, Color accent) {
        Panel^ card = gcnew Panel();
        card->Location = Drawing::Point(x, y);
        card->Size = Drawing::Size(w, h);
        card->BackColor = UiTheme::BgCard;

        Panel^ bar = gcnew Panel();
        bar->Location = Drawing::Point(0, 0);
        bar->Size = Drawing::Size(5, h);
        bar->BackColor = accent;
        card->Controls->Add(bar);

        Label^ lblTitle = gcnew Label();
        lblTitle->Text = heading;
        lblTitle->UseMnemonic = false;
        lblTitle->Location = Drawing::Point(18, 12);
        lblTitle->Size = Drawing::Size(w - 30, 26);
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 11.5f, FontStyle::Bold);
        lblTitle->ForeColor = UiTheme::TextPrimary;
        card->Controls->Add(lblTitle);

        Label^ lblBody = gcnew Label();
        lblBody->Text = body;
        lblBody->Location = Drawing::Point(18, 42);
        lblBody->Size = Drawing::Size(w - 32, h - 52);
        lblBody->Font = gcnew Drawing::Font(L"Segoe UI", 9.6f, FontStyle::Regular);
        lblBody->ForeColor = Color::FromArgb(203, 213, 225);
        card->Controls->Add(lblBody);

        return card;
    }

    void InitializeComponent() {
        UiTheme::ApplyFormDefaults(this, engine_, L"Hangman — Rules & Controls", 760, 560);

        Label^ title = gcnew Label();
        title->Text = L"HOW TO PLAY HANGMAN";
        title->Location = Drawing::Point(28, 20);
        title->Size = Drawing::Size(700, 36);
        title->Font = gcnew Drawing::Font(L"Segoe UI", 19.0f, FontStyle::Bold);
        title->ForeColor = UiTheme::TextPrimary;
        this->Controls->Add(title);

        Label^ sub = gcnew Label();
        sub->Text = L"Guess the hidden word letter by letter before the figure is completed or the timer reaches zero.";
        sub->Location = Drawing::Point(30, 56);
        sub->Size = Drawing::Size(700, 22);
        sub->ForeColor = UiTheme::TextMuted;
        this->Controls->Add(sub);

        this->Controls->Add(MakeCard(
            28, 92, 342, 165,
            L"1. Core Objective & Rules",
            L"• A secret word is drawn from the selected topic.\n"
            L"• Each underscore (_) marks one hidden letter.\n"
            L"• Correct letters reveal all matching positions.\n"
            L"• Wrong letters add one segment to the gallows.\n"
            L"• Already guessed letters cannot be penalized twice.",
            UiTheme::Primary));

        this->Controls->Add(MakeCard(
            390, 92, 342, 165,
            L"2. Victory & Defeat Conditions",
            L"• Victory: Reveal every hidden letter before running\n"
            L"  out of lives (and before the timer hits 00:00).\n"
            L"• Defeat: Wrong guesses reach the stage limit or\n"
            L"  the countdown timer expires.\n"
            L"• Every completed round saves to records.csv.",
            UiTheme::Success));

        this->Controls->Add(MakeCard(
            28, 274, 342, 198,
            L"3. Difficulty Levels & Scoring",
            L"• Easy:   8 lives  |  150 sec  |  x1.0 score\n"
            L"• Medium: 6 lives  |  120 sec  |  x1.5 score\n"
            L"• Hard:   5 lives  |   90 sec  |  x2.0 score\n\n"
            L"• Hit: (50 × count + 15 × (streak − 1)) × mult\n"
            L"• Miss: −10 pts   |   Win Bonus: time×2 + lives×30",
            UiTheme::Warning));

        this->Controls->Add(MakeCard(
            390, 274, 342, 198,
            L"4. Controls, Hints & Undo",
            L"• Mouse: Click letters on the QWERTY keyboard.\n"
            L"• Keyboard: Press A–Z keys directly to guess.\n"
            L"• F1 / Hint (FIFO Queue): Reveals up to 4 staged\n"
            L"  clues, ending with a letter reveal (−25 pts).\n"
            L"• Ctrl+Z / Undo (LIFO Stack): Reverts the latest\n"
            L"  letter guess (up to 2 undos/round, −15 pts).\n"
            L"• Esc / Pause: Pauses or resumes the round timer.",
            Color::FromArgb(56, 189, 248)));

        Button^ btnBack = gcnew Button();
        btnBack->Text = L"Back to Menu";
        btnBack->Location = Drawing::Point(290, 494);
        btnBack->Size = Drawing::Size(180, 42);
        UiTheme::StyleButton(btnBack, UiTheme::Primary, UiTheme::PrimaryHov, 10.5f, true);
        btnBack->Click += gcnew EventHandler(this, &RulesForm::OnBackClick);
        this->Controls->Add(btnBack);
    }

    void OnBackClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        this->Close();
    }

public:
    RulesForm(HangmanCore::GameEngine* engine) : engine_(engine) {
        InitializeComponent();
    }
};

} // namespace HangmanApp
