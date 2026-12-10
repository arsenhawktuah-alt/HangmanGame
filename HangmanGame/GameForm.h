#pragma once

#include "AlgoStatsForm.h"
#include "RecordsForm.h"
#include "ResultForm.h"
#include "UiTheme.h"

namespace HangmanApp {

public ref class GameForm : public Form {
private:
    HangmanCore::GameEngine* engine_;
    Timer^ roundTimer_;
    Label^ lblPlayer_;
    Label^ lblMode_;
    Label^ lblScore_;
    Label^ lblLives_;
    Label^ lblTimer_;
    Button^ btnPause_;
    Panel^ gallowsPanel_;
    Panel^ wordPanel_;
    Label^ lblFeedback_;
    Label^ lblHintText_;
    Label^ lblWrongLetters_;
    Label^ lblMoveLog_;
    Button^ btnHint_;
    Button^ btnUndo_;
    array<Button^, 2>^ keyButtons_;
    Color feedbackColor_;
    bool openRecordsOnClose_;

    void InitializeComponent() {
        UiTheme::ApplyFormDefaults(this, engine_, L"Hangman — Active Game", 980, 646);
        this->KeyPreview = true;
        this->KeyDown += gcnew KeyEventHandler(this, &GameForm::OnFormKeyDown);
        this->FormClosing += gcnew FormClosingEventHandler(this, &GameForm::OnFormClosing);

        // Top HUD panel
        Panel^ hud = gcnew Panel();
        hud->Location = Drawing::Point(0, 0);
        hud->Size = Drawing::Size(980, 64);
        hud->BackColor = UiTheme::BgCard;
        this->Controls->Add(hud);

        lblPlayer_ = gcnew Label();
        lblPlayer_->Location = Drawing::Point(20, 10);
        lblPlayer_->Size = Drawing::Size(195, 24);
        lblPlayer_->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
        lblPlayer_->ForeColor = UiTheme::TextPrimary;
        hud->Controls->Add(lblPlayer_);

        lblMode_ = gcnew Label();
        lblMode_->Location = Drawing::Point(20, 34);
        lblMode_->Size = Drawing::Size(235, 20);
        lblMode_->Font = gcnew Drawing::Font(L"Segoe UI", 8.6f, FontStyle::Bold);
        lblMode_->ForeColor = UiTheme::AccentSoft;
        hud->Controls->Add(lblMode_);

        lblScore_ = gcnew Label();
        lblScore_->Location = Drawing::Point(270, 16);
        lblScore_->Size = Drawing::Size(140, 32);
        lblScore_->BackColor = UiTheme::BgDark;
        lblScore_->ForeColor = Color::FromArgb(253, 224, 71);
        lblScore_->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
        lblScore_->TextAlign = ContentAlignment::MiddleCenter;
        hud->Controls->Add(lblScore_);

        lblLives_ = gcnew Label();
        lblLives_->Location = Drawing::Point(422, 16);
        lblLives_->Size = Drawing::Size(130, 32);
        lblLives_->BackColor = UiTheme::BgDark;
        lblLives_->ForeColor = Color::FromArgb(52, 211, 153);
        lblLives_->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
        lblLives_->TextAlign = ContentAlignment::MiddleCenter;
        hud->Controls->Add(lblLives_);

        lblTimer_ = gcnew Label();
        lblTimer_->Location = Drawing::Point(564, 16);
        lblTimer_->Size = Drawing::Size(116, 32);
        lblTimer_->BackColor = UiTheme::BgDark;
        lblTimer_->ForeColor = Color::FromArgb(56, 189, 248);
        lblTimer_->Font = gcnew Drawing::Font(L"Consolas", 11.5f, FontStyle::Bold);
        lblTimer_->TextAlign = ContentAlignment::MiddleCenter;
        hud->Controls->Add(lblTimer_);

        btnPause_ = gcnew Button();
        btnPause_->Text = L"Pause";
        btnPause_->Location = Drawing::Point(698, 15);
        btnPause_->Size = Drawing::Size(84, 34);
        UiTheme::StyleButton(btnPause_, UiTheme::KeyDefault, UiTheme::BorderMuted, 9.0f, true);
        btnPause_->Click += gcnew EventHandler(this, &GameForm::OnPauseClick);
        hud->Controls->Add(btnPause_);

        Button^ btnRestart = gcnew Button();
        btnRestart->Text = L"New Word";
        btnRestart->Location = Drawing::Point(790, 15);
        btnRestart->Size = Drawing::Size(92, 34);
        UiTheme::StyleButton(btnRestart, UiTheme::Primary, UiTheme::PrimaryHov, 8.8f, true);
        btnRestart->Click += gcnew EventHandler(this, &GameForm::OnNewWordClick);
        hud->Controls->Add(btnRestart);

        Button^ btnMenu = gcnew Button();
        btnMenu->Text = L"Menu";
        btnMenu->Location = Drawing::Point(890, 15);
        btnMenu->Size = Drawing::Size(72, 34);
        UiTheme::StyleButton(btnMenu, Color::FromArgb(127, 29, 29), UiTheme::Danger, 8.8f, true);
        btnMenu->Click += gcnew EventHandler(this, &GameForm::OnMenuClick);
        hud->Controls->Add(btnMenu);

        // Left Gallows Card
        gallowsPanel_ = gcnew Panel();
        gallowsPanel_->Location = Drawing::Point(24, 84);
        gallowsPanel_->Size = Drawing::Size(330, 480);
        gallowsPanel_->BackColor = UiTheme::BgCard;
        gallowsPanel_->Paint += gcnew PaintEventHandler(this, &GameForm::OnGallowsPaint);
        this->Controls->Add(gallowsPanel_);

        // Right Gameplay Column
        wordPanel_ = gcnew Panel();
        wordPanel_->Location = Drawing::Point(374, 84);
        wordPanel_->Size = Drawing::Size(582, 114);
        wordPanel_->BackColor = UiTheme::BgCard;
        wordPanel_->Paint += gcnew PaintEventHandler(this, &GameForm::OnWordPaint);
        this->Controls->Add(wordPanel_);

        lblFeedback_ = gcnew Label();
        lblFeedback_->Location = Drawing::Point(374, 210);
        lblFeedback_->Size = Drawing::Size(582, 38);
        lblFeedback_->BackColor = Color::FromArgb(30, 27, 75);
        lblFeedback_->ForeColor = UiTheme::TextPrimary;
        lblFeedback_->Font = gcnew Drawing::Font(L"Segoe UI", 9.8f, FontStyle::Bold);
        lblFeedback_->TextAlign = ContentAlignment::MiddleCenter;
        this->Controls->Add(lblFeedback_);

        // Clue + Wrong Letters Card
        Panel^ infoCard = gcnew Panel();
        infoCard->Location = Drawing::Point(374, 258);
        infoCard->Size = Drawing::Size(582, 74);
        infoCard->BackColor = UiTheme::BgCard;
        this->Controls->Add(infoCard);

        lblHintText_ = gcnew Label();
        lblHintText_->Location = Drawing::Point(14, 10);
        lblHintText_->Size = Drawing::Size(554, 28);
        lblHintText_->Font = gcnew Drawing::Font(L"Segoe UI", 9.3f, FontStyle::Italic);
        lblHintText_->ForeColor = Color::FromArgb(253, 224, 71);
        lblHintText_->Text = L"Hint: Click \"Hint (Queue)\" or press F1 to dequeue a progressive clue (−25 pts).";
        infoCard->Controls->Add(lblHintText_);

        lblWrongLetters_ = gcnew Label();
        lblWrongLetters_->Location = Drawing::Point(14, 42);
        lblWrongLetters_->Size = Drawing::Size(554, 24);
        lblWrongLetters_->Font = gcnew Drawing::Font(L"Consolas", 9.8f, FontStyle::Bold);
        lblWrongLetters_->ForeColor = Color::FromArgb(248, 113, 113);
        infoCard->Controls->Add(lblWrongLetters_);

        // 3-Row QWERTY Keyboard built from 2D char array via nested loops (Lecture 5).
        Panel^ kbCard = gcnew Panel();
        kbCard->Location = Drawing::Point(374, 344);
        kbCard->Size = Drawing::Size(582, 166);
        kbCard->BackColor = UiTheme::BgCard;
        this->Controls->Add(kbCard);

        keyButtons_ = gcnew array<Button^, 2>(HangmanCore::GameEngine::KEYBOARD_ROWS, HangmanCore::GameEngine::KEYBOARD_COLS);
        int keyW = 50;
        int keyH = 44;
        int gapX = 6;
        int gapY = 8;
        int rowCounts[3] = { 10, 9, 7 };

        for (int r = 0; r < HangmanCore::GameEngine::KEYBOARD_ROWS; ++r) {
            int rowWidth = rowCounts[r] * keyW + (rowCounts[r] - 1) * gapX;
            int startX = (kbCard->Width - rowWidth) / 2;
            int y = 12 + r * (keyH + gapY);
            for (int c = 0; c < HangmanCore::GameEngine::KEYBOARD_COLS; ++c) {
                char letter = HangmanCore::GameEngine::KEYBOARD_LAYOUT[r][c];
                if (letter == '\0') {
                    continue;
                }
                Button^ btn = gcnew Button();
                btn->Text = gcnew String(letter, 1);
                btn->Tag = static_cast<int>(letter);
                btn->Location = Drawing::Point(startX + c * (keyW + gapX), y);
                btn->Size = Drawing::Size(keyW, keyH);
                btn->TabStop = false;
                UiTheme::StyleButton(btn, UiTheme::KeyDefault, UiTheme::BorderMuted, 11.0f, true);
                btn->Click += gcnew EventHandler(this, &GameForm::OnLetterButtonClick);
                kbCard->Controls->Add(btn);
                keyButtons_[r, c] = btn;
            }
        }

        // Action row (Hint FIFO Queue, Undo LIFO Stack, Reset Same Word, Algo Inspector)
        btnHint_ = gcnew Button();
        btnHint_->Location = Drawing::Point(374, 522);
        btnHint_->Size = Drawing::Size(166, 42);
        UiTheme::StyleButton(btnHint_, UiTheme::Warning, Color::FromArgb(251, 191, 36), 9.4f, true);
        btnHint_->TabStop = false;
        btnHint_->Click += gcnew EventHandler(this, &GameForm::OnHintClick);
        this->Controls->Add(btnHint_);

        btnUndo_ = gcnew Button();
        btnUndo_->Location = Drawing::Point(552, 522);
        btnUndo_->Size = Drawing::Size(166, 42);
        UiTheme::StyleButton(btnUndo_, Color::FromArgb(14, 116, 144), Color::FromArgb(56, 189, 248), 9.4f, true);
        btnUndo_->TabStop = false;
        btnUndo_->Click += gcnew EventHandler(this, &GameForm::OnUndoClick);
        this->Controls->Add(btnUndo_);

        Button^ btnRetry = gcnew Button();
        btnRetry->Text = L"Reset Word";
        btnRetry->Location = Drawing::Point(730, 522);
        btnRetry->Size = Drawing::Size(108, 42);
        UiTheme::StyleButton(btnRetry, UiTheme::KeyDefault, UiTheme::BorderMuted, 9.0f, false);
        btnRetry->TabStop = false;
        btnRetry->Click += gcnew EventHandler(this, &GameForm::OnResetSameWord);
        this->Controls->Add(btnRetry);

        Button^ btnAlgo = gcnew Button();
        btnAlgo->Text = L"Inspector";
        btnAlgo->Location = Drawing::Point(848, 522);
        btnAlgo->Size = Drawing::Size(108, 42);
        UiTheme::StyleButton(btnAlgo, UiTheme::BgCard, UiTheme::PrimaryHov, 9.0f, true);
        btnAlgo->TabStop = false;
        btnAlgo->Click += gcnew EventHandler(this, &GameForm::OnInspectorClick);
        this->Controls->Add(btnAlgo);

        // Bottom recursive linked-list move log strip
        Panel^ logBar = gcnew Panel();
        logBar->Location = Drawing::Point(24, 580);
        logBar->Size = Drawing::Size(932, 46);
        logBar->BackColor = UiTheme::BgCardAlt;
        this->Controls->Add(logBar);

        lblMoveLog_ = gcnew Label();
        lblMoveLog_->Location = Drawing::Point(14, 6);
        lblMoveLog_->Size = Drawing::Size(904, 34);
        lblMoveLog_->Font = gcnew Drawing::Font(L"Consolas", 8.6f, FontStyle::Regular);
        lblMoveLog_->ForeColor = UiTheme::TextMuted;
        lblMoveLog_->TextAlign = ContentAlignment::MiddleLeft;
        lblMoveLog_->AutoEllipsis = true;
        logBar->Controls->Add(lblMoveLog_);

        // Round countdown Timer (1 second interval)
        roundTimer_ = gcnew Timer();
        roundTimer_->Interval = 1000;
        roundTimer_->Tick += gcnew EventHandler(this, &GameForm::OnTimerTick);

        feedbackColor_ = Color::FromArgb(30, 27, 75);
        UpdateGame();
        roundTimer_->Start();
    }

    void OnGallowsPaint(Object^ sender, PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
        g->Clear(UiTheme::BgCard);

        int errors = engine_->GetErrors();
        int maxErr = engine_->GetMaxErrors();
        auto state = engine_->GetState();

        // Title caption inside gallows card
        Drawing::Font^ capFont = gcnew Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
        StringFormat^ sfCenter = gcnew StringFormat();
        sfCenter->Alignment = StringAlignment::Center;
        sfCenter->LineAlignment = StringAlignment::Center;
        g->DrawString(
            String::Format(L"STAGE  {0}  /  {1}", errors, maxErr),
            capFont, gcnew SolidBrush(UiTheme::TextMuted), RectangleF(0, 12, 330, 22), sfCenter);

        // Stage thresholds depend on difficulty (8 Easy, 6 Medium, 5 Hard).
        bool showBase = (maxErr != 8) || (errors >= 1);
        bool showMast = (maxErr != 8) || (errors >= 2);
        bool showBeam = (maxErr != 8) || (errors >= 3);
        bool showHead = (maxErr == 8) ? (errors >= 4) : (errors >= 1);
        bool showBody = (maxErr == 8) ? (errors >= 5) : (errors >= 2);
        bool showLArm = (maxErr == 8) ? (errors >= 6) : (errors >= 3);
        bool showRArm = (maxErr == 8) ? (errors >= 7) : ((maxErr == 5) ? (errors >= 3) : (errors >= 4));
        bool showLLeg = (maxErr == 8) ? (errors >= 8) : ((maxErr == 5) ? (errors >= 4) : (errors >= 5));
        bool showRLeg = (maxErr == 8) ? (errors >= 8) : ((maxErr == 5) ? (errors >= 5) : (errors >= 6));

        Pen^ guidePen = gcnew Pen(Color::FromArgb(40, 148, 163, 184), 6.0f);
        guidePen->StartCap = LineCap::Round;
        guidePen->EndCap = LineCap::Round;
        g->DrawLine(guidePen, 48, 398, 282, 398);
        g->DrawLine(guidePen, 102, 398, 102, 74);
        g->DrawLine(guidePen, 102, 74, 224, 74);
        g->DrawLine(guidePen, 102, 124, 152, 74);

        Pen^ woodPen = gcnew Pen(Color::FromArgb(226, 232, 240), 7.5f);
        woodPen->StartCap = LineCap::Round;
        woodPen->EndCap = LineCap::Round;
        if (showBase) {
            g->DrawLine(woodPen, 48, 398, 282, 398);
        }
        if (showMast) {
            g->DrawLine(woodPen, 102, 398, 102, 74);
            g->DrawLine(woodPen, 102, 124, 152, 74);
        }
        if (showBeam) {
            g->DrawLine(woodPen, 102, 74, 224, 74);
            Pen^ ropePen = gcnew Pen(Color::FromArgb(245, 158, 11), 4.0f);
            g->DrawLine(ropePen, 224, 74, 224, 128);
        }

        Color figColor = (state == HangmanCore::GameState::Victory)
            ? UiTheme::Success
            : (state == HangmanCore::GameState::Defeat ? Color::FromArgb(248, 113, 113) : Color::FromArgb(56, 189, 248));
        Pen^ figPen = gcnew Pen(figColor, 5.5f);
        figPen->StartCap = LineCap::Round;
        figPen->EndCap = LineCap::Round;

        if (showHead) {
            g->FillEllipse(gcnew SolidBrush(Color::FromArgb(28, figColor)), 192, 128, 64, 64);
            g->DrawEllipse(figPen, 192, 128, 64, 64);
            Pen^ facePen = gcnew Pen(figColor, 2.5f);
            if (state == HangmanCore::GameState::Defeat) {
                g->DrawLine(facePen, 207, 148, 217, 158);
                g->DrawLine(facePen, 217, 148, 207, 158);
                g->DrawLine(facePen, 231, 148, 241, 158);
                g->DrawLine(facePen, 241, 148, 231, 158);
                g->DrawArc(facePen, 210, 168, 28, 14, 190, 160);
            } else if (state == HangmanCore::GameState::Victory) {
                g->FillEllipse(gcnew SolidBrush(figColor), 209, 149, 7, 7);
                g->FillEllipse(gcnew SolidBrush(figColor), 232, 149, 7, 7);
                g->DrawArc(facePen, 209, 160, 30, 18, 15, 150);
            } else {
                g->FillEllipse(gcnew SolidBrush(figColor), 209, 150, 7, 7);
                g->FillEllipse(gcnew SolidBrush(figColor), 232, 150, 7, 7);
                g->DrawLine(facePen, 213, 172, 235, 172);
            }
        }
        if (showBody) {
            g->DrawLine(figPen, 224, 192, 224, 288);
        }
        if (showLArm) {
            int endY = (state == HangmanCore::GameState::Victory) ? 200 : 254;
            g->DrawLine(figPen, 224, 216, 178, endY);
        }
        if (showRArm) {
            int endY = (state == HangmanCore::GameState::Victory) ? 200 : 254;
            g->DrawLine(figPen, 224, 216, 270, endY);
        }
        if (showLLeg) {
            g->DrawLine(figPen, 224, 288, 186, 352);
        }
        if (showRLeg) {
            g->DrawLine(figPen, 224, 288, 262, 352);
        }

        // Visual life pip strip at bottom of card
        int pipSize = 18;
        int pipGap = 10;
        int totalPipW = maxErr * pipSize + (maxErr - 1) * pipGap;
        int px0 = (330 - totalPipW) / 2;
        for (int i = 0; i < maxErr; ++i) {
            bool alive = i < (maxErr - errors);
            Color pc = alive ? UiTheme::Success : Color::FromArgb(71, 85, 105);
            g->FillEllipse(gcnew SolidBrush(pc), px0 + i * (pipSize + pipGap), 428, pipSize, pipSize);
        }

        // Paused overlay
        if (state == HangmanCore::GameState::Paused) {
            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(195, 15, 23, 42)), 0, 0, 330, 480);
            Drawing::Font^ pf = gcnew Drawing::Font(L"Segoe UI", 24.0f, FontStyle::Bold);
            g->DrawString(L"PAUSED", pf, Brushes::White, RectangleF(0, 195, 330, 48), sfCenter);
            Drawing::Font^ ps = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Regular);
            g->DrawString(L"Press Esc or Resume to continue", ps, Brushes::LightGray, RectangleF(0, 245, 330, 24), sfCenter);
        }
    }

    void OnWordPaint(Object^ sender, PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
        g->Clear(UiTheme::BgCard);

        bool paused = (engine_->GetState() == HangmanCore::GameState::Paused);
        std::string masked = engine_->GetMaskedWord();
        int len = static_cast<int>(masked.length());
        if (len <= 0) return;

        int maxAvail = wordPanel_->Width - 36;
        int gap = (len > 9) ? 6 : 9;
        int tileW = (maxAvail - (len - 1) * gap) / len;
        if (tileW > 54) tileW = 54;
        if (tileW < 34) tileW = 34;
        int tileH = 66;
        int totalW = len * tileW + (len - 1) * gap;
        int startX = (wordPanel_->Width - totalW) / 2;
        int y = 24;

        Drawing::Font^ tf = gcnew Drawing::Font(L"Consolas", (tileW >= 46) ? 24.0f : 19.0f, FontStyle::Bold);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;

        for (int i = 0; i < len; ++i) {
            float x = static_cast<float>(startX + i * (tileW + gap));
            char ch = paused ? '?' : masked[static_cast<std::size_t>(i)];
            bool revealed = (!paused && ch != '_');
            Color fill = revealed ? Color::FromArgb(30, 58, 138) : UiTheme::BgDark;
            Color border = revealed ? UiTheme::PrimaryHov : UiTheme::BorderMuted;
            GraphicsPath^ rp = UiTheme::CreateRoundedRect(x, static_cast<float>(y), static_cast<float>(tileW), static_cast<float>(tileH), 10.0f);
            g->FillPath(gcnew SolidBrush(fill), rp);
            g->DrawPath(gcnew Pen(border, 2.0f), rp);
            String^ display = (ch == '_') ? L"" : gcnew String(ch, 1);
            g->DrawString(display, tf, Brushes::White, RectangleF(x, static_cast<float>(y), static_cast<float>(tileW), static_cast<float>(tileH - 6)), sf);
            if (ch == '_') {
                g->DrawLine(gcnew Pen(UiTheme::AccentSoft, 3.0f), x + 10.0f, static_cast<float>(y + tileH - 13), x + tileW - 10.0f, static_cast<float>(y + tileH - 13));
            }
        }
    }

    void HandleGuess(char letter) {
        auto outcome = engine_->ProcessGuess(letter);
        switch (outcome) {
        case HangmanCore::GuessOutcome::Correct:
            feedbackColor_ = Color::FromArgb(6, 78, 59);
            UiTheme::PlaySound(engine_, "correct.wav");
            break;
        case HangmanCore::GuessOutcome::Wrong:
            feedbackColor_ = Color::FromArgb(127, 29, 29);
            UiTheme::PlaySound(engine_, "wrong.wav");
            break;
        case HangmanCore::GuessOutcome::AlreadyUsed:
        case HangmanCore::GuessOutcome::InvalidChar:
            feedbackColor_ = Color::FromArgb(120, 53, 15);
            break;
        default:
            return;
        }
        UpdateGame();
        CheckRoundFinishedModal();
    }

    void CheckRoundFinishedModal() {
        auto state = engine_->GetState();
        if (state != HangmanCore::GameState::Victory && state != HangmanCore::GameState::Defeat) {
            return;
        }
        roundTimer_->Stop();
        UiTheme::PlaySound(engine_, (state == HangmanCore::GameState::Victory) ? "win.wav" : "lose.wav");
        ResultForm^ res = gcnew ResultForm(engine_);
        res->ShowDialog(this);
        if (res->ChosenAction == ResultAction::PlayAgain) {
            engine_->StartGame(engine_->GetPlayerName());
            lblHintText_->Text = L"Hint: Click \"Hint (Queue)\" or press F1 to dequeue a progressive clue (−25 pts).";
            feedbackColor_ = Color::FromArgb(30, 27, 75);
            UpdateGame();
            roundTimer_->Start();
        } else if (res->ChosenAction == ResultAction::OpenRecords) {
            openRecordsOnClose_ = true;
            engine_->ReturnToMenu();
            this->Close();
        } else {
            engine_->ReturnToMenu();
            this->Close();
        }
    }

    void OnLetterButtonClick(Object^ sender, EventArgs^ e) {
        Button^ btn = safe_cast<Button^>(sender);
        char letter = static_cast<char>(safe_cast<int>(btn->Tag));
        HandleGuess(letter);
    }

    void OnFormKeyDown(Object^ sender, KeyEventArgs^ e) {
        if (e->KeyCode == Keys::Escape) {
            OnPauseClick(nullptr, nullptr);
            e->SuppressKeyPress = true;
            return;
        }
        if (e->KeyCode == Keys::F1) {
            OnHintClick(nullptr, nullptr);
            e->SuppressKeyPress = true;
            return;
        }
        if (e->Control && e->KeyCode == Keys::Z) {
            OnUndoClick(nullptr, nullptr);
            e->SuppressKeyPress = true;
            return;
        }
        if (!e->Control && !e->Alt && e->KeyCode >= Keys::A && e->KeyCode <= Keys::Z) {
            char ch = static_cast<char>('A' + (static_cast<int>(e->KeyCode) - static_cast<int>(Keys::A)));
            HandleGuess(ch);
            e->SuppressKeyPress = true;
        }
    }

    void OnHintClick(Object^ sender, EventArgs^ e) {
        std::string hintMsg;
        bool ok = engine_->UseHint(hintMsg);
        lblHintText_->Text = UiTheme::ToManaged(hintMsg);
        feedbackColor_ = ok ? Color::FromArgb(120, 53, 15) : Color::FromArgb(51, 65, 85);
        if (ok) {
            UiTheme::PlaySound(engine_, "hint.wav");
        }
        UpdateGame();
        CheckRoundFinishedModal();
    }

    void OnUndoClick(Object^ sender, EventArgs^ e) {
        std::string msg;
        bool ok = engine_->UndoLastMove(msg);
        feedbackColor_ = ok ? Color::FromArgb(14, 116, 144) : Color::FromArgb(51, 65, 85);
        if (ok) {
            UiTheme::PlaySound(engine_, "click.wav");
        }
        UpdateGame();
    }

    void OnPauseClick(Object^ sender, EventArgs^ e) {
        engine_->TogglePause();
        feedbackColor_ = Color::FromArgb(51, 65, 85);
        UiTheme::PlaySound(engine_, "click.wav");
        UpdateGame();
    }

    void OnNewWordClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        engine_->StartGame(engine_->GetPlayerName());
        lblHintText_->Text = L"Hint: Click \"Hint (Queue)\" or press F1 to dequeue a progressive clue (−25 pts).";
        feedbackColor_ = Color::FromArgb(30, 27, 75);
        UpdateGame();
        roundTimer_->Start();
    }

    void OnResetSameWord(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        engine_->ResetGame();
        lblHintText_->Text = L"Hint: Round reset. Click \"Hint (Queue)\" to dequeue clues again.";
        feedbackColor_ = Color::FromArgb(30, 27, 75);
        UpdateGame();
        roundTimer_->Start();
    }

    void OnInspectorClick(Object^ sender, EventArgs^ e) {
        bool wasPlaying = (engine_->GetState() == HangmanCore::GameState::Playing);
        if (wasPlaying) engine_->TogglePause();
        UpdateGame();
        AlgoStatsForm^ dlg = gcnew AlgoStatsForm(engine_);
        dlg->ShowDialog(this);
        if (wasPlaying) engine_->TogglePause();
        UpdateGame();
    }

    void OnMenuClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        roundTimer_->Stop();
        engine_->ReturnToMenu();
        this->Close();
    }

    void OnTimerTick(Object^ sender, EventArgs^ e) {
        engine_->UpdateTimerTick();
        UpdateGame();
        CheckRoundFinishedModal();
    }

    void OnFormClosing(Object^ sender, FormClosingEventArgs^ e) {
        if (roundTimer_ != nullptr) {
            roundTimer_->Stop();
        }
    }

public:
    GameForm(HangmanCore::GameEngine* engine) : engine_(engine), openRecordsOnClose_(false) {
        InitializeComponent();
    }

    property bool OpenRecordsOnClose {
        bool get() { return openRecordsOnClose_; }
    }

    void ApplyHintLabel(String^ text) {
        lblHintText_->Text = text;
    }

    void UpdateGame() {
        bool playing = (engine_->GetState() == HangmanCore::GameState::Playing);
        bool paused = (engine_->GetState() == HangmanCore::GameState::Paused);

        lblPlayer_->Text = L"Player: " + UiTheme::ToManaged(engine_->GetPlayerName());
        lblMode_->Text = String::Format(
            L"{0}  •  {1}",
            UiTheme::ToManaged(HangmanCore::GameEngine::DifficultyToString(engine_->GetSettings().difficulty)),
            UiTheme::ToManaged(engine_->GetCurrentCategory()));

        lblScore_->Text = String::Format(L"Score: {0}", engine_->GetScore());
        int left = engine_->GetMaxErrors() - engine_->GetErrors();
        lblLives_->Text = String::Format(L"Lives: {0} / {1}", left, engine_->GetMaxErrors());
        lblLives_->ForeColor = (left <= 1) ? Color::FromArgb(248, 113, 113)
                             : (left <= 2) ? Color::FromArgb(251, 191, 36)
                                           : Color::FromArgb(52, 211, 153);

        if (engine_->GetSettings().timerEnabled) {
            int rem = engine_->GetRemainingTime();
            lblTimer_->Text = String::Format(L"{0:00}:{1:00}", rem / 60, rem % 60);
            lblTimer_->ForeColor = (rem <= 15) ? Color::FromArgb(248, 113, 113)
                                 : (rem <= 35) ? Color::FromArgb(251, 191, 36)
                                               : Color::FromArgb(56, 189, 248);
        } else {
            int el = engine_->GetElapsedTime();
            lblTimer_->Text = String::Format(L"+{0:00}:{1:00}", el / 60, el % 60);
            lblTimer_->ForeColor = UiTheme::TextMuted;
        }

        btnPause_->Text = paused ? L"Resume" : L"Pause";
        lblFeedback_->Text = UiTheme::ToManaged(engine_->GetLastFeedback());
        lblFeedback_->BackColor = feedbackColor_;
        lblWrongLetters_->Text = L"Wrong letters: " + UiTheme::ToManaged(engine_->GetWrongLettersText());
        lblMoveLog_->Text = L"Move Log (Linked List): " + UiTheme::ToManaged(engine_->GetMoveHistoryText());

        btnHint_->Text = String::Format(L"Hint (Queue: {0})", engine_->GetRemainingHints());
        btnHint_->Enabled = playing && (engine_->GetRemainingHints() > 0);
        btnUndo_->Text = String::Format(L"Undo (Stack: {0})", engine_->GetRemainingUndos());
        btnUndo_->Enabled = playing && (engine_->GetRemainingUndos() > 0) && (engine_->GetUndoStackSize() > 0);

        for (int r = 0; r < HangmanCore::GameEngine::KEYBOARD_ROWS; ++r) {
            for (int c = 0; c < HangmanCore::GameEngine::KEYBOARD_COLS; ++c) {
                Button^ btn = keyButtons_[r, c];
                if (btn == nullptr) continue;
                char letter = static_cast<char>(safe_cast<int>(btn->Tag));
                int status = engine_->GetLetterStatus(letter);
                if (status == 1) {
                    btn->BackColor = UiTheme::KeyHit;
                    btn->FlatAppearance->BorderColor = Color::FromArgb(52, 211, 153);
                    btn->Enabled = false;
                } else if (status == -1) {
                    btn->BackColor = UiTheme::KeyMiss;
                    btn->FlatAppearance->BorderColor = Color::FromArgb(185, 28, 28);
                    btn->Enabled = false;
                } else {
                    btn->BackColor = UiTheme::KeyDefault;
                    btn->FlatAppearance->BorderColor = UiTheme::BorderMuted;
                    btn->Enabled = playing;
                }
            }
        }

        gallowsPanel_->Invalidate();
        wordPanel_->Invalidate();
    }
};

} // namespace HangmanApp
