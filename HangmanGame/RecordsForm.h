#pragma once

#include "UiTheme.h"

namespace HangmanApp {

public ref class RecordsForm : public Form {
private:
    HangmanCore::GameEngine* engine_;
    DataGridView^ grid_;
    ComboBox^ cmbSort_;
    TextBox^ txtSearch_;
    Label^ lblStatus_;
    Label^ lblKpi_;
    int lastSortIndex_;

    void PopulateGrid(const std::vector<HangmanCore::PlayerRecord>& rows) {
        grid_->Rows->Clear();
        for (std::size_t i = 0; i < rows.size(); ++i) {
            const HangmanCore::PlayerRecord& r = rows[i];
            int rowIdx = grid_->Rows->Add(
                static_cast<int>(i + 1),
                UiTheme::ToManaged(r.playerName),
                r.score,
                UiTheme::ToManaged(r.difficulty),
                r.won ? L"Win" : L"Loss",
                r.errors,
                r.elapsedSec,
                String::Format(System::Globalization::CultureInfo::InvariantCulture, L"{0:0.0}%", r.accuracy),
                UiTheme::ToManaged(r.word));
            grid_->Rows[rowIdx]->Cells[4]->Style->ForeColor = r.won
                ? Color::FromArgb(52, 211, 153)
                : Color::FromArgb(248, 113, 113);
            grid_->Rows[rowIdx]->Cells[4]->Style->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        }
        grid_->ClearSelection();
    }

    void RefreshKpis() {
        HangmanCore::RecordsStats st = engine_->ComputeRecordsStats();
        lblKpi_->Text = String::Format(
            System::Globalization::CultureInfo::InvariantCulture,
            L"Total: {0}    |    Wins: {1}    |    Best: {2} pts    |    Lowest: {3} pts    |    Average: {4:0.0} pts",
            st.count, st.wins, st.maxScore, st.minScore, st.averageScore);
    }

    void ApplyCurrentSort() {
        int idx = cmbSort_->SelectedIndex;
        if (idx < 0 || idx > 4) idx = 0;
        lastSortIndex_ = idx;
        int comparisons = 0;
        std::vector<HangmanCore::PlayerRecord> sorted =
            engine_->GetSortedRecords(static_cast<HangmanCore::SortMethod>(idx), comparisons);
        PopulateGrid(sorted);
        lblStatus_->Text = String::Format(
            L"Sorted {0} record(s) using {1}  —  {2} comparison(s).",
            static_cast<int>(sorted.size()), cmbSort_->SelectedItem->ToString(), comparisons);
        lblStatus_->ForeColor = UiTheme::AccentSoft;
        RefreshKpis();
    }

    void InitializeComponent() {
        UiTheme::ApplyFormDefaults(this, engine_, L"Hangman — High Scores & Sorting", 900, 595);

        Label^ title = gcnew Label();
        title->Text = L"LEADERBOARD & SEARCH / SORT LAB";
        title->UseMnemonic = false;
        title->Location = Drawing::Point(26, 18);
        title->Size = Drawing::Size(848, 34);
        title->Font = gcnew Drawing::Font(L"Segoe UI", 17.5f, FontStyle::Bold);
        this->Controls->Add(title);

        lblKpi_ = gcnew Label();
        lblKpi_->Location = Drawing::Point(26, 58);
        lblKpi_->Size = Drawing::Size(848, 34);
        lblKpi_->BackColor = UiTheme::BgCard;
        lblKpi_->ForeColor = Color::FromArgb(226, 232, 240);
        lblKpi_->Font = gcnew Drawing::Font(L"Segoe UI", 9.8f, FontStyle::Bold);
        lblKpi_->TextAlign = ContentAlignment::MiddleCenter;
        this->Controls->Add(lblKpi_);

        // Toolbar card
        Panel^ bar = gcnew Panel();
        bar->Location = Drawing::Point(26, 102);
        bar->Size = Drawing::Size(848, 56);
        bar->BackColor = UiTheme::BgCard;
        this->Controls->Add(bar);

        Label^ lSort = gcnew Label();
        lSort->Text = L"Sort:";
        lSort->Location = Drawing::Point(12, 17);
        lSort->Size = Drawing::Size(40, 22);
        lSort->ForeColor = UiTheme::TextMuted;
        bar->Controls->Add(lSort);

        cmbSort_ = gcnew ComboBox();
        cmbSort_->Location = Drawing::Point(54, 14);
        cmbSort_->Size = Drawing::Size(236, 28);
        cmbSort_->DropDownStyle = ComboBoxStyle::DropDownList;
        cmbSort_->BackColor = UiTheme::BgDark;
        cmbSort_->ForeColor = UiTheme::TextPrimary;
        cmbSort_->FlatStyle = FlatStyle::Flat;
        cmbSort_->Items->Add(L"Bubble Sort (Score ↓)");
        cmbSort_->Items->Add(L"Insertion Sort (Name A–Z)");
        cmbSort_->Items->Add(L"Selection Sort (Time ↑)");
        cmbSort_->Items->Add(L"Merge Sort (Accuracy ↓)");
        cmbSort_->Items->Add(L"Shell Sort (Score ↓)");
        cmbSort_->SelectedIndex = 0;
        cmbSort_->SelectedIndexChanged += gcnew EventHandler(this, &RecordsForm::OnSortChanged);
        bar->Controls->Add(cmbSort_);

        Label^ lFind = gcnew Label();
        lFind->Text = L"Player:";
        lFind->Location = Drawing::Point(304, 17);
        lFind->Size = Drawing::Size(50, 22);
        lFind->ForeColor = UiTheme::TextMuted;
        bar->Controls->Add(lFind);

        txtSearch_ = gcnew TextBox();
        txtSearch_->Location = Drawing::Point(358, 15);
        txtSearch_->Size = Drawing::Size(146, 26);
        txtSearch_->BackColor = UiTheme::BgDark;
        txtSearch_->ForeColor = UiTheme::TextPrimary;
        txtSearch_->BorderStyle = BorderStyle::FixedSingle;
        bar->Controls->Add(txtSearch_);

        Button^ btnLin = gcnew Button();
        btnLin->Text = L"Linear Search";
        btnLin->Location = Drawing::Point(514, 12);
        btnLin->Size = Drawing::Size(110, 32);
        UiTheme::StyleButton(btnLin, UiTheme::Primary, UiTheme::PrimaryHov, 8.8f, true);
        btnLin->Click += gcnew EventHandler(this, &RecordsForm::OnLinearSearch);
        bar->Controls->Add(btnLin);

        Button^ btnBin = gcnew Button();
        btnBin->Text = L"Binary Search";
        btnBin->Location = Drawing::Point(632, 12);
        btnBin->Size = Drawing::Size(112, 32);
        UiTheme::StyleButton(btnBin, Color::FromArgb(14, 116, 144), Color::FromArgb(56, 189, 248), 8.8f, true);
        btnBin->Click += gcnew EventHandler(this, &RecordsForm::OnBinarySearch);
        bar->Controls->Add(btnBin);

        Button^ btnReset = gcnew Button();
        btnReset->Text = L"Reset";
        btnReset->Location = Drawing::Point(752, 12);
        btnReset->Size = Drawing::Size(82, 32);
        UiTheme::StyleButton(btnReset, UiTheme::KeyDefault, UiTheme::BorderMuted, 8.8f, false);
        btnReset->Click += gcnew EventHandler(this, &RecordsForm::OnResetView);
        bar->Controls->Add(btnReset);

        lblStatus_ = gcnew Label();
        lblStatus_->Location = Drawing::Point(26, 165);
        lblStatus_->Size = Drawing::Size(848, 22);
        lblStatus_->Font = gcnew Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Italic);
        lblStatus_->ForeColor = UiTheme::AccentSoft;
        this->Controls->Add(lblStatus_);

        // DataGridView
        grid_ = gcnew DataGridView();
        grid_->Location = Drawing::Point(26, 194);
        grid_->Size = Drawing::Size(848, 326);
        grid_->BackgroundColor = UiTheme::BgCard;
        grid_->GridColor = UiTheme::BorderMuted;
        grid_->BorderStyle = BorderStyle::None;
        grid_->AllowUserToAddRows = false;
        grid_->AllowUserToDeleteRows = false;
        grid_->AllowUserToResizeRows = false;
        grid_->ReadOnly = true;
        grid_->RowHeadersVisible = false;
        grid_->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        grid_->EnableHeadersVisualStyles = false;
        grid_->ColumnHeadersHeight = 36;
        grid_->RowTemplate->Height = 32;

        grid_->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(30, 27, 75);
        grid_->ColumnHeadersDefaultCellStyle->ForeColor = UiTheme::TextPrimary;
        grid_->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        grid_->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;

        grid_->DefaultCellStyle->BackColor = UiTheme::BgCard;
        grid_->DefaultCellStyle->ForeColor = UiTheme::TextPrimary;
        grid_->DefaultCellStyle->SelectionBackColor = Color::FromArgb(67, 56, 202);
        grid_->DefaultCellStyle->SelectionForeColor = Color::White;
        grid_->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
        grid_->AlternatingRowsDefaultCellStyle->BackColor = UiTheme::BgCardAlt;

        array<String^>^ cols = { L"#", L"Player", L"Score", L"Difficulty", L"Result", L"Errors", L"Time (s)", L"Accuracy", L"Word" };
        array<int>^ widths = { 44, 148, 86, 98, 76, 68, 82, 94, 150 };
        for (int i = 0; i < cols->Length; ++i) {
            int cIdx = grid_->Columns->Add(L"col" + i, cols[i]);
            grid_->Columns[cIdx]->Width = widths[i];
            grid_->Columns[cIdx]->SortMode = DataGridViewColumnSortMode::NotSortable;
        }
        this->Controls->Add(grid_);

        // Bottom actions
        Button^ btnExport = gcnew Button();
        btnExport->Text = L"Export Report (.txt)";
        btnExport->Location = Drawing::Point(26, 535);
        btnExport->Size = Drawing::Size(175, 40);
        UiTheme::StyleButton(btnExport, UiTheme::Success, Color::FromArgb(52, 211, 153), 9.5f, true);
        btnExport->Click += gcnew EventHandler(this, &RecordsForm::OnExportClick);
        this->Controls->Add(btnExport);

        Button^ btnClear = gcnew Button();
        btnClear->Text = L"Clear Records";
        btnClear->Location = Drawing::Point(214, 535);
        btnClear->Size = Drawing::Size(145, 40);
        UiTheme::StyleButton(btnClear, Color::FromArgb(127, 29, 29), UiTheme::Danger, 9.5f, false);
        btnClear->Click += gcnew EventHandler(this, &RecordsForm::OnClearClick);
        this->Controls->Add(btnClear);

        Button^ btnClose = gcnew Button();
        btnClose->Text = L"Back to Menu";
        btnClose->Location = Drawing::Point(704, 535);
        btnClose->Size = Drawing::Size(170, 40);
        UiTheme::StyleButton(btnClose, UiTheme::Primary, UiTheme::PrimaryHov, 9.8f, true);
        btnClose->Click += gcnew EventHandler(this, &RecordsForm::OnCloseClick);
        this->Controls->Add(btnClose);

        ApplyCurrentSort();
    }

    void OnSortChanged(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        ApplyCurrentSort();
    }

    void OnLinearSearch(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        std::string query = UiTheme::ToNative(txtSearch_->Text);
        int sortCmp = 0;
        std::vector<HangmanCore::PlayerRecord> current =
            engine_->GetSortedRecords(static_cast<HangmanCore::SortMethod>(lastSortIndex_), sortCmp);
        std::vector<int> matches;
        int cmp = 0;
        int firstIdx = HangmanCore::GameEngine::LinearSearchRecordsByName(current, query, matches, cmp);
        std::vector<HangmanCore::PlayerRecord> filtered;
        for (int idx : matches) {
            filtered.push_back(current[static_cast<std::size_t>(idx)]);
        }
        PopulateGrid(filtered);
        if (firstIdx >= 0) {
            lblStatus_->Text = String::Format(
                L"Linear Search O(n): found {0} match(es), first index = {1} ({2} comparisons).",
                static_cast<int>(filtered.size()), firstIdx, cmp);
            lblStatus_->ForeColor = Color::FromArgb(52, 211, 153);
        } else {
            lblStatus_->Text = String::Format(
                L"Linear Search O(n): no player matching \"{0}\" (returned -1 after {1} comparisons).",
                txtSearch_->Text, cmp);
            lblStatus_->ForeColor = Color::FromArgb(248, 113, 113);
        }
    }

    void OnBinarySearch(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        std::string query = HangmanCore::GameEngine::Trim(UiTheme::ToNative(txtSearch_->Text));
        if (query.empty()) {
            lblStatus_->Text = L"Binary Search O(log n): enter an exact player name (e.g. Amina).";
            lblStatus_->ForeColor = Color::FromArgb(251, 191, 36);
            return;
        }
        int sortCmp = 0;
        std::vector<HangmanCore::PlayerRecord> sorted =
            engine_->GetSortedRecords(HangmanCore::SortMethod::InsertionNameAsc, sortCmp);
        int binCmp = 0;
        int idx = HangmanCore::GameEngine::BinarySearchRecordExact(sorted, query, binCmp);
        PopulateGrid(sorted);
        if (idx >= 0) {
            grid_->Rows[idx]->Selected = true;
            grid_->FirstDisplayedScrollingRowIndex = idx;
            lblStatus_->Text = String::Format(
                L"Binary Search O(log n) after Insertion Sort ({0} cmp): exact match at index {1} in {2} comparison(s)!",
                sortCmp, idx, binCmp);
            lblStatus_->ForeColor = Color::FromArgb(52, 211, 153);
        } else {
            lblStatus_->Text = String::Format(
                L"Binary Search O(log n): exact name \"{0}\" not found (returned -1 after {1} comparison(s)).",
                txtSearch_->Text, binCmp);
            lblStatus_->ForeColor = Color::FromArgb(248, 113, 113);
        }
    }

    void OnResetView(Object^ sender, EventArgs^ e) {
        txtSearch_->Clear();
        UiTheme::PlaySound(engine_, "click.wav");
        ApplyCurrentSort();
    }

    void OnExportClick(Object^ sender, EventArgs^ e) {
        std::string outPath = engine_->ResolvePath("data\\leaderboard_report.txt");
        if (engine_->ExportRecordsReport(outPath)) {
            UiTheme::PlaySound(engine_, "hint.wav");
            MessageBox::Show(
                L"Formatted report exported to:\n" + UiTheme::ToManaged(outPath),
                L"Export Complete", MessageBoxButtons::OK, MessageBoxIcon::Information);
        } else {
            MessageBox::Show(L"Unable to write report file.", L"Export Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void OnClearClick(Object^ sender, EventArgs^ e) {
        auto ans = MessageBox::Show(
            L"Clear all saved leaderboard records and binary lifetime statistics?",
            L"Confirm Clear", MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
        if (ans == System::Windows::Forms::DialogResult::Yes) {
            engine_->ClearRecords();
            ApplyCurrentSort();
        }
    }

    void OnCloseClick(Object^ sender, EventArgs^ e) {
        UiTheme::PlaySound(engine_, "click.wav");
        this->Close();
    }

public:
    RecordsForm(HangmanCore::GameEngine* engine) : engine_(engine), lastSortIndex_(0) {
        InitializeComponent();
    }
};

} // namespace HangmanApp
