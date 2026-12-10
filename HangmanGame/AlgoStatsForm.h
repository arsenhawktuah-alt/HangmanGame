#pragma once

#include "UiTheme.h"

namespace HangmanApp {

public ref class AlgoStatsForm : public Form {
private:
    HangmanCore::GameEngine* engine_;
    ComboBox^ cmbStart_;
    TextBox^ txtReport_;
    Panel^ graphPanel_;

    void RefreshReport(Object^ sender, EventArgs^ e) {
        int start = cmbStart_->SelectedIndex;
        if (start < 0) start = 0;
        txtReport_->Text = UiTheme::ToManaged(engine_->BuildAlgorithmsInspectorReport(start));
        graphPanel_->Invalidate();
    }

    void OnGraphPaint(Object^ sender, PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
        g->Clear(UiTheme::BgCard);

        Drawing::Font^ hdrFont = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        g->DrawString(L"Weighted Topic Mastery Graph (Dijkstra Shortest Cost -> Node 4)", hdrFont, Brushes::White, 14.0f, 10.0f);

        array<Point>^ pts = {
            Drawing::Point(75, 118),   // 0: Countries
            Drawing::Point(230, 62),   // 1: Programming
            Drawing::Point(390, 152),  // 2: Data Structures
            Drawing::Point(565, 68),   // 3: Algorithms
            Drawing::Point(725, 118)   // 4: Grand Mastery
        };
        array<String^>^ labels = {
            L"0: Countries", L"1: Program.", L"2: Data Str.", L"3: Algorithms", L"4: Mastery"
        };
        array<int, 2>^ edges = {
            {0, 1, 2}, {0, 2, 5}, {1, 2, 2}, {1, 3, 6}, {2, 3, 3}, {2, 4, 8}, {3, 4, 2}
        };

        int start = cmbStart_->SelectedIndex;
        if (start < 0) start = 0;
        std::string dText = engine_->RunMasteryDijkstra(start, 4);

        Pen^ basePen = gcnew Pen(Color::FromArgb(100, 116, 139), 2.5f);
        Pen^ bestPen = gcnew Pen(UiTheme::Success, 4.0f);
        Drawing::Font^ wFont = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);

        for (int i = 0; i < edges->GetLength(0); ++i) {
            int u = edges[i, 0];
            int v = edges[i, 1];
            int w = edges[i, 2];
            std::string seg1 = std::to_string(u) + ":" ;
            std::string seg2 = std::to_string(v) + ":" ;
            std::size_t p1 = dText.find(seg1);
            std::size_t p2 = dText.find(seg2);
            bool onPath = false;
            if (p1 != std::string::npos && p2 != std::string::npos && p1 < p2) {
                std::size_t arrow = dText.find(" -> ", p1);
                if (arrow != std::string::npos && arrow + 4 == p2) {
                    onPath = true;
                }
            }
            g->DrawLine(onPath ? bestPen : basePen, pts[u], pts[v]);
            float mx = (pts[u].X + pts[v].X) * 0.5f - 10.0f;
            float my = (pts[u].Y + pts[v].Y) * 0.5f - 10.0f;
            g->FillEllipse(gcnew SolidBrush(UiTheme::BgDark), mx, my, 20.0f, 20.0f);
            g->DrawEllipse(gcnew Pen(onPath ? UiTheme::Success : UiTheme::BorderMuted, 1.5f), mx, my, 20.0f, 20.0f);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            g->DrawString(w.ToString(), wFont, onPath ? Brushes::LightGreen : Brushes::LightGray, RectangleF(mx, my, 20.0f, 20.0f), sf);
        }

        Drawing::Font^ nFont = gcnew Drawing::Font(L"Segoe UI", 8.3f, FontStyle::Bold);
        for (int i = 0; i < 5; ++i) {
            Color fill = (i == start) ? UiTheme::Primary : (i == 4 ? UiTheme::Success : UiTheme::KeyDefault);
            Rectangle rect(pts[i].X - 48, pts[i].Y - 19, 96, 38);
            GraphicsPath^ rp = UiTheme::CreateRoundedRect(static_cast<float>(rect.X), static_cast<float>(rect.Y), static_cast<float>(rect.Width), static_cast<float>(rect.Height), 10.0f);
            g->FillPath(gcnew SolidBrush(fill), rp);
            g->DrawPath(gcnew Pen(UiTheme::TextPrimary, 1.5f), rp);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            g->DrawString(labels[i], nFont, Brushes::White, RectangleF(static_cast<float>(rect.X), static_cast<float>(rect.Y), static_cast<float>(rect.Width), static_cast<float>(rect.Height)), sf);
        }
    }

    void InitializeComponent() {
        UiTheme::ApplyFormDefaults(this, engine_, L"Hangman — Data Structures & Algorithms Inspector", 860, 620);

        Label^ title = gcnew Label();
        title->Text = L"LIVE ALGORITHMS & DATA STRUCTURES INSPECTOR";
        title->UseMnemonic = false;
        title->Location = Drawing::Point(24, 16);
        title->Size = Drawing::Size(812, 32);
        title->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        this->Controls->Add(title);

        Label^ lStart = gcnew Label();
        lStart->Text = L"Start Graph Vertex (BFS / DFS / Dijkstra):";
        lStart->Location = Drawing::Point(24, 58);
        lStart->Size = Drawing::Size(265, 24);
        lStart->ForeColor = UiTheme::TextMuted;
        this->Controls->Add(lStart);

        cmbStart_ = gcnew ComboBox();
        cmbStart_->Location = Drawing::Point(292, 55);
        cmbStart_->Size = Drawing::Size(220, 26);
        cmbStart_->DropDownStyle = ComboBoxStyle::DropDownList;
        cmbStart_->BackColor = UiTheme::BgCard;
        cmbStart_->ForeColor = UiTheme::TextPrimary;
        cmbStart_->FlatStyle = FlatStyle::Flat;
        for (const std::string& node : engine_->GetTopicGraphNodes()) {
            cmbStart_->Items->Add(UiTheme::ToManaged(node));
        }
        cmbStart_->SelectedIndex = 0;
        cmbStart_->SelectedIndexChanged += gcnew EventHandler(this, &AlgoStatsForm::RefreshReport);
        this->Controls->Add(cmbStart_);

        Button^ btnRefresh = gcnew Button();
        btnRefresh->Text = L"Refresh State";
        btnRefresh->Location = Drawing::Point(526, 53);
        btnRefresh->Size = Drawing::Size(125, 30);
        UiTheme::StyleButton(btnRefresh, UiTheme::Primary, UiTheme::PrimaryHov, 9.0f, true);
        btnRefresh->Click += gcnew EventHandler(this, &AlgoStatsForm::RefreshReport);
        this->Controls->Add(btnRefresh);

        graphPanel_ = gcnew Panel();
        graphPanel_->Location = Drawing::Point(24, 94);
        graphPanel_->Size = Drawing::Size(812, 192);
        graphPanel_->BackColor = UiTheme::BgCard;
        graphPanel_->Paint += gcnew PaintEventHandler(this, &AlgoStatsForm::OnGraphPaint);
        this->Controls->Add(graphPanel_);

        txtReport_ = gcnew TextBox();
        txtReport_->Location = Drawing::Point(24, 298);
        txtReport_->Size = Drawing::Size(812, 256);
        txtReport_->Multiline = true;
        txtReport_->ReadOnly = true;
        txtReport_->ScrollBars = ScrollBars::Vertical;
        txtReport_->BackColor = Color::FromArgb(11, 18, 32);
        txtReport_->ForeColor = Color::FromArgb(203, 213, 225);
        txtReport_->Font = gcnew Drawing::Font(L"Consolas", 9.3f, FontStyle::Regular);
        txtReport_->BorderStyle = BorderStyle::FixedSingle;
        this->Controls->Add(txtReport_);

        Button^ btnClose = gcnew Button();
        btnClose->Text = L"Close";
        btnClose->Location = Drawing::Point(696, 566);
        btnClose->Size = Drawing::Size(140, 38);
        UiTheme::StyleButton(btnClose, UiTheme::Primary, UiTheme::PrimaryHov, 9.8f, true);
        btnClose->Click += gcnew EventHandler(this, &AlgoStatsForm::OnCloseClick);
        this->Controls->Add(btnClose);

        RefreshReport(nullptr, nullptr);
    }

    void OnCloseClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        this->Close();
    }

public:
    AlgoStatsForm(HangmanCore::GameEngine* engine) : engine_(engine) {
        InitializeComponent();
    }
};

} // namespace HangmanApp
