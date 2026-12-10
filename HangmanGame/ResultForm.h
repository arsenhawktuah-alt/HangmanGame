#pragma once

#include "UiTheme.h"

namespace HangmanApp {

public enum class ResultAction {
    MainMenu = 0,
    PlayAgain = 1,
    OpenRecords = 2
};

public ref class ResultForm : public Form {
private:
    HangmanCore::GameEngine* engine_;
    ResultAction chosenAction_;

    Panel^ MakeStatTile(int x, int y, int w, int h, String^ label, String^ value, Color valColor) {
        Panel^ p = gcnew Panel();
        p->Location = Drawing::Point(x, y);
        p->Size = Drawing::Size(w, h);
        p->BackColor = UiTheme::BgDark;

        Label^ lv = gcnew Label();
        lv->Text = value;
        lv->Location = Drawing::Point(4, 10);
        lv->Size = Drawing::Size(w - 8, 30);
        lv->Font = gcnew Drawing::Font(L"Segoe UI", 15.0f, FontStyle::Bold);
        lv->ForeColor = valColor;
        lv->TextAlign = ContentAlignment::MiddleCenter;
        p->Controls->Add(lv);

        Label^ ll = gcnew Label();
        ll->Text = label;
        ll->Location = Drawing::Point(4, 42);
        ll->Size = Drawing::Size(w - 8, 18);
        ll->Font = gcnew Drawing::Font(L"Segoe UI", 8.4f, FontStyle::Regular);
        ll->ForeColor = UiTheme::TextMuted;
        ll->TextAlign = ContentAlignment::MiddleCenter;
        p->Controls->Add(ll);

        return p;
    }

    void InitializeComponent() {
        bool won = (engine_->GetState() == HangmanCore::GameState::Victory);
        Color accent = won ? UiTheme::Success : UiTheme::Danger;
        UiTheme::ApplyFormDefaults(this, engine_, won ? L"Hangman — Victory!" : L"Hangman — Game Over", 580, 505);

        PictureBox^ pic = gcnew PictureBox();
        pic->Location = Drawing::Point(242, 22);
        pic->Size = Drawing::Size(96, 96);
        pic->SizeMode = PictureBoxSizeMode::Zoom;
        pic->Image = UiTheme::LoadImageSafe(engine_, won ? "resources\\victory.png" : "resources\\defeat.png");
        this->Controls->Add(pic);

        Label^ lblHeading = gcnew Label();
        lblHeading->Text = won ? L"VICTORY!" : (engine_->IsTimedOut() ? L"TIME'S UP!" : L"GAME OVER");
        lblHeading->Location = Drawing::Point(24, 126);
        lblHeading->Size = Drawing::Size(532, 42);
        lblHeading->Font = gcnew Drawing::Font(L"Segoe UI", 24.0f, FontStyle::Bold);
        lblHeading->ForeColor = accent;
        lblHeading->TextAlign = ContentAlignment::MiddleCenter;
        this->Controls->Add(lblHeading);

        Label^ lblBadge = gcnew Label();
        if (engine_->IsNewBestScore()) {
            lblBadge->Text = L"NEW PERSONAL BEST RECORD SAVED!";
            lblBadge->ForeColor = Color::FromArgb(253, 224, 71);
        } else {
            lblBadge->Text = String::Format(
                L"Result automatically saved for {0} in data/records.csv",
                UiTheme::ToManaged(engine_->GetPlayerName()));
            lblBadge->ForeColor = UiTheme::TextMuted;
        }
        lblBadge->Location = Drawing::Point(24, 168);
        lblBadge->Size = Drawing::Size(532, 22);
        lblBadge->Font = gcnew Drawing::Font(L"Segoe UI", 9.3f, FontStyle::Bold);
        lblBadge->TextAlign = ContentAlignment::MiddleCenter;
        this->Controls->Add(lblBadge);

        Panel^ card = gcnew Panel();
        card->Location = Drawing::Point(30, 202);
        card->Size = Drawing::Size(520, 224);
        card->BackColor = UiTheme::BgCard;
        this->Controls->Add(card);

        Label^ lblWordTitle = gcnew Label();
        lblWordTitle->Text = String::Format(L"SECRET WORD ({0})", UiTheme::ToManaged(engine_->GetCurrentCategory())->ToUpper());
        lblWordTitle->Location = Drawing::Point(16, 12);
        lblWordTitle->Size = Drawing::Size(488, 18);
        lblWordTitle->Font = gcnew Drawing::Font(L"Segoe UI", 8.2f, FontStyle::Bold);
        lblWordTitle->ForeColor = UiTheme::AccentSoft;
        lblWordTitle->TextAlign = ContentAlignment::MiddleCenter;
        card->Controls->Add(lblWordTitle);

        Label^ lblWord = gcnew Label();
        lblWord->Text = UiTheme::ToManaged(engine_->GetSecretWord());
        lblWord->Location = Drawing::Point(16, 30);
        lblWord->Size = Drawing::Size(488, 34);
        lblWord->Font = gcnew Drawing::Font(L"Consolas", 20.0f, FontStyle::Bold);
        lblWord->ForeColor = UiTheme::TextPrimary;
        lblWord->TextAlign = ContentAlignment::MiddleCenter;
        card->Controls->Add(lblWord);

        Label^ lblHint = gcnew Label();
        lblHint->Text = UiTheme::ToManaged(engine_->GetCurrentHint());
        lblHint->Location = Drawing::Point(20, 64);
        lblHint->Size = Drawing::Size(480, 20);
        lblHint->Font = gcnew Drawing::Font(L"Segoe UI", 8.8f, FontStyle::Italic);
        lblHint->ForeColor = UiTheme::TextMuted;
        lblHint->TextAlign = ContentAlignment::MiddleCenter;
        card->Controls->Add(lblHint);

        int tw = 152;
        int th = 62;
        card->Controls->Add(MakeStatTile(18,  94, tw, th, L"FINAL SCORE", engine_->GetScore().ToString() + L" pts", Color::FromArgb(253, 224, 71)));
        card->Controls->Add(MakeStatTile(184, 94, tw, th, L"RANK GRADE", UiTheme::ToManaged(engine_->GetGrade()), accent));
        card->Controls->Add(MakeStatTile(350, 94, tw, th, L"ACCURACY", String::Format(System::Globalization::CultureInfo::InvariantCulture, L"{0:0.0}%", engine_->GetAccuracy()), Color::FromArgb(56, 189, 248)));

        card->Controls->Add(MakeStatTile(18,  160, tw, th, L"ERRORS USED", String::Format(L"{0} / {1}", engine_->GetErrors(), engine_->GetMaxErrors()), UiTheme::TextPrimary));
        card->Controls->Add(MakeStatTile(184, 160, tw, th, L"TIME ELAPSED", String::Format(L"{0} sec", engine_->GetElapsedTime()), UiTheme::TextPrimary));
        card->Controls->Add(MakeStatTile(350, 160, tw, th, L"DIFFICULTY", UiTheme::ToManaged(HangmanCore::GameEngine::DifficultyToString(engine_->GetSettings().difficulty)), UiTheme::AccentSoft));

        Button^ btnAgain = gcnew Button();
        btnAgain->Text = L"Play Again";
        btnAgain->Location = Drawing::Point(30, 444);
        btnAgain->Size = Drawing::Size(166, 44);
        UiTheme::StyleButton(btnAgain, UiTheme::Primary, UiTheme::PrimaryHov, 10.2f, true);
        btnAgain->Click += gcnew EventHandler(this, &ResultForm::OnPlayAgain);
        this->Controls->Add(btnAgain);

        Button^ btnRec = gcnew Button();
        btnRec->Text = L"Records";
        btnRec->Location = Drawing::Point(208, 444);
        btnRec->Size = Drawing::Size(164, 44);
        UiTheme::StyleButton(btnRec, UiTheme::Success, Color::FromArgb(52, 211, 153), 10.2f, true);
        btnRec->Click += gcnew EventHandler(this, &ResultForm::OnRecords);
        this->Controls->Add(btnRec);

        Button^ btnMenu = gcnew Button();
        btnMenu->Text = L"Main Menu";
        btnMenu->Location = Drawing::Point(384, 444);
        btnMenu->Size = Drawing::Size(166, 44);
        UiTheme::StyleButton(btnMenu, UiTheme::KeyDefault, UiTheme::BorderMuted, 10.2f, false);
        btnMenu->Click += gcnew EventHandler(this, &ResultForm::OnMenu);
        this->Controls->Add(btnMenu);
    }

    void OnPlayAgain(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        chosenAction_ = ResultAction::PlayAgain;
        this->Close();
    }

    void OnRecords(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        chosenAction_ = ResultAction::OpenRecords;
        this->Close();
    }

    void OnMenu(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        chosenAction_ = ResultAction::MainMenu;
        this->Close();
    }

public:
    ResultForm(HangmanCore::GameEngine* engine) : engine_(engine), chosenAction_(ResultAction::MainMenu) {
        InitializeComponent();
    }

    property ResultAction ChosenAction {
        ResultAction get() { return chosenAction_; }
    }
};

} // namespace HangmanApp
