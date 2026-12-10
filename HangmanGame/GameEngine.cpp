#include "GameEngine.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <limits>
#include <queue>
#include <random>
#include <sstream>
#include <utility>

namespace HangmanCore {

const int GameEngine::DIFFICULTY_MAX_ERRORS[3] = { 8, 6, 5 };
const int GameEngine::DIFFICULTY_TIME_LIMIT[3] = { 150, 120, 90 };
const double GameEngine::DIFFICULTY_MULTIPLIER[3] = { 1.0, 1.5, 2.0 };

const char GameEngine::KEYBOARD_LAYOUT[KEYBOARD_ROWS][KEYBOARD_COLS] = {
    { 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P' },
    { 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', '\0' },
    { 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '\0', '\0', '\0' }
};

// -------------------- MoveStack (LIFO Array Stack) --------------------

bool MoveStack::Push(const MoveSnapshot& value) {
    if (topIndex_ == CAPACITY - 1) {
        return false; // Prevent stack overflow.
    }
    data_[++topIndex_] = value;
    return true;
}

bool MoveStack::Pop(MoveSnapshot& removed) {
    if (topIndex_ == -1) {
        return false; // Prevent stack underflow.
    }
    removed = data_[topIndex_--];
    return true;
}

bool MoveStack::Empty() const {
    return topIndex_ == -1;
}

int MoveStack::Size() const {
    return topIndex_ + 1;
}

void MoveStack::Clear() {
    topIndex_ = -1;
}

// -------------------- HintQueue (FIFO Circular Queue) --------------------

bool HintQueue::Enqueue(const std::string& value) {
    if (count_ == CAPACITY) {
        return false; // Queue is full.
    }
    data_[rearIndex_] = value;
    rearIndex_ = (rearIndex_ + 1) % CAPACITY; // Modulo wrap-around avoids shifting.
    ++count_;
    return true;
}

bool HintQueue::Dequeue(std::string& removed) {
    if (count_ == 0) {
        return false; // Queue is empty.
    }
    removed = data_[frontIndex_];
    frontIndex_ = (frontIndex_ + 1) % CAPACITY;
    --count_;
    return true;
}

bool HintQueue::Empty() const {
    return count_ == 0;
}

int HintQueue::Size() const {
    return count_;
}

void HintQueue::Clear() {
    frontIndex_ = 0;
    rearIndex_ = 0;
    count_ = 0;
}

// -------------------- LetterHashTable (Separate Chaining) --------------------

LetterHashTable::LetterHashTable() : buckets_(BUCKET_COUNT), entryCount_(0) {}

std::size_t LetterHashTable::HashKey(const std::string& key, std::size_t bucketCount) {
    std::size_t hash = 0;
    for (unsigned char ch : key) {
        hash = hash * 31 + ch;
    }
    return hash % bucketCount;
}

void LetterHashTable::Insert(const std::string& key, int value) {
    std::size_t index = HashKey(key, buckets_.size());
    for (Entry& e : buckets_[index]) {
        if (e.key == key) {
            e.value = value;
            return;
        }
    }
    buckets_[index].push_back({ key, value });
    ++entryCount_;
}

bool LetterHashTable::Find(const std::string& key, int& outValue) const {
    std::size_t index = HashKey(key, buckets_.size());
    for (const Entry& e : buckets_[index]) {
        if (e.key == key) {
            outValue = e.value;
            return true;
        }
    }
    return false;
}

bool LetterHashTable::Remove(const std::string& key) {
    std::size_t index = HashKey(key, buckets_.size());
    auto& chain = buckets_[index];
    for (std::size_t i = 0; i < chain.size(); ++i) {
        if (chain[i].key == key) {
            chain.erase(chain.begin() + static_cast<std::ptrdiff_t>(i));
            --entryCount_;
            return true;
        }
    }
    return false;
}

void LetterHashTable::Clear() {
    for (auto& chain : buckets_) {
        chain.clear();
    }
    entryCount_ = 0;
}

double LetterHashTable::GetLoadFactor() const {
    return static_cast<double>(entryCount_) / static_cast<double>(buckets_.size());
}

std::size_t LetterHashTable::GetBucketCount() const {
    return buckets_.size();
}

std::size_t LetterHashTable::GetEntryCount() const {
    return entryCount_;
}

std::string LetterHashTable::DescribeBuckets() const {
    std::ostringstream oss;
    bool any = false;
    for (std::size_t i = 0; i < buckets_.size(); ++i) {
        if (buckets_[i].empty()) {
            continue;
        }
        any = true;
        oss << "  Bucket [" << std::setw(2) << i << "]: ";
        for (std::size_t j = 0; j < buckets_[i].size(); ++j) {
            if (j > 0) oss << " -> ";
            oss << buckets_[i][j].key << ":" << (buckets_[i][j].value > 0 ? "HIT" : "MISS");
        }
        oss << "\r\n";
    }
    if (!any) {
        oss << "  (empty — guess letters in a round to populate hash buckets)\r\n";
    }
    return oss.str();
}

// -------------------- WordBST (Binary Search Tree) --------------------

WordBST::~WordBST() {
    Clear();
}

void WordBST::DestroyRec(TreeNode* node) {
    if (node == nullptr) {
        return; // Base case: empty subtree.
    }
    DestroyRec(node->left);
    DestroyRec(node->right);
    delete node;
}

void WordBST::InorderRec(const TreeNode* node, std::vector<std::string>& outWords) {
    if (node == nullptr) {
        return;
    }
    InorderRec(node->left, outWords);
    outWords.push_back(node->word);
    InorderRec(node->right, outWords);
}

void WordBST::Insert(const std::string& word) {
    if (word.empty()) {
        return;
    }
    if (root_ == nullptr) {
        root_ = new TreeNode{ word, nullptr, nullptr };
        ++size_;
        return;
    }
    TreeNode* current = root_;
    while (true) {
        if (word == current->word) {
            return; // Keep unique solved words only.
        }
        if (word < current->word) {
            if (current->left == nullptr) {
                current->left = new TreeNode{ word, nullptr, nullptr };
                ++size_;
                return;
            }
            current = current->left;
        } else {
            if (current->right == nullptr) {
                current->right = new TreeNode{ word, nullptr, nullptr };
                ++size_;
                return;
            }
            current = current->right;
        }
    }
}

std::vector<std::string> WordBST::GetSortedWords() const {
    std::vector<std::string> result;
    result.reserve(static_cast<std::size_t>(size_));
    InorderRec(root_, result);
    return result;
}

int WordBST::Size() const {
    return size_;
}

void WordBST::Clear() {
    DestroyRec(root_);
    root_ = nullptr;
    size_ = 0;
}

// -------------------- GameEngine --------------------

GameEngine::GameEngine() {
    BuildTopicGraph();
}

GameEngine::~GameEngine() {
    ClearMoveLog();
}

void GameEngine::Initialize(const std::string& baseDir) {
    baseDir_ = baseDir;
    while (!baseDir_.empty() && (baseDir_.back() == '\\' || baseDir_.back() == '/')) {
        baseDir_.pop_back();
    }
    LoadSettings();
    LoadWords();
    LoadRecords();
    LoadBinaryStats();
    AppendLog("Application initialized. Words loaded: " + std::to_string(wordBank_.size()) +
              ", records loaded: " + std::to_string(records_.size()));
}

std::string GameEngine::ResolvePath(const std::string& relativePath) const {
    if (relativePath.size() >= 2 && relativePath[1] == ':') {
        return relativePath;
    }
    std::vector<std::string> candidates;
    if (!baseDir_.empty()) {
        candidates.push_back(baseDir_ + "\\" + relativePath);
        candidates.push_back(baseDir_ + "\\HangmanGame\\" + relativePath);
        candidates.push_back(baseDir_ + "\\..\\..\\" + relativePath);
        candidates.push_back(baseDir_ + "\\..\\..\\HangmanGame\\" + relativePath);
    }
    candidates.push_back(relativePath);

    for (const std::string& candidate : candidates) {
        std::ifstream probe(candidate);
        if (probe.is_open()) {
            return candidate;
        }
    }
    if (!baseDir_.empty()) {
        return baseDir_ + "\\" + relativePath;
    }
    return relativePath;
}

std::string GameEngine::ToUpperAscii(const std::string& input) {
    std::string out = input;
    for (char& ch : out) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

std::string GameEngine::ToLowerAscii(const std::string& input) {
    std::string out = input;
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

std::string GameEngine::Trim(const std::string& input) {
    std::size_t first = input.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = input.find_last_not_of(" \t\r\n");
    return input.substr(first, last - first + 1);
}

std::string GameEngine::SanitizeCsvField(const std::string& input) {
    std::string cleaned = Trim(input);
    for (char& ch : cleaned) {
        if (ch == ',' || ch == '\n' || ch == '\r') {
            ch = ' ';
        }
    }
    return cleaned.empty() ? "Player" : cleaned;
}

std::string GameEngine::DifficultyToString(Difficulty diff) {
    switch (diff) {
    case Difficulty::Easy:   return "Easy";
    case Difficulty::Medium: return "Medium";
    case Difficulty::Hard:   return "Hard";
    default:                 return "Medium";
    }
}

Difficulty GameEngine::StringToDifficulty(const std::string& text) {
    std::string low = ToLowerAscii(Trim(text));
    if (low == "easy" || low == "0") {
        return Difficulty::Easy;
    }
    if (low == "hard" || low == "2") {
        return Difficulty::Hard;
    }
    return Difficulty::Medium;
}

void GameEngine::ApplyScoreDelta(int* scorePtr, int delta) {
    if (scorePtr == nullptr) {
        return; // Always verify pointer before dereferencing (Lecture 6).
    }
    *scorePtr += delta;
    if (*scorePtr < 0) {
        *scorePtr = 0;
    }
}

int GameEngine::CountRemainingLettersRec(const std::string& masked, int length) {
    if (length <= 0) {
        return 0; // Base case: empty prefix contains zero hidden characters.
    }
    int currentHidden = (masked[static_cast<std::size_t>(length - 1)] == '_') ? 1 : 0;
    return currentHidden + CountRemainingLettersRec(masked, length - 1);
}

void GameEngine::SeedDefaultWords() {
    wordBank_ = {
        // Programming
        { "LOOP", "Programming", Difficulty::Easy, "Control structure that repeats a block of commands" },
        { "CODE", "Programming", Difficulty::Easy, "Instructions written in a programming language" },
        { "CHAR", "Programming", Difficulty::Easy, "Primitive C++ type that holds a single symbol" },
        { "BOOL", "Programming", Difficulty::Easy, "Logical type storing only true or false" },
        { "ARRAY", "Programming", Difficulty::Easy, "Indexed collection of elements of the same type" },
        { "STRING", "Programming", Difficulty::Medium, "Sequence of characters provided by the <string> header" },
        { "SWITCH", "Programming", Difficulty::Medium, "Multi-way branching statement using case labels" },
        { "POINTER", "Programming", Difficulty::Medium, "Variable that stores the memory address of another object" },
        { "STREAM", "Programming", Difficulty::Medium, "Abstraction used by iostream and fstream for I/O" },
        { "STRUCT", "Programming", Difficulty::Medium, "User-defined type grouping related public fields" },
        { "COMPILER", "Programming", Difficulty::Hard, "Translates C++ source code into machine object files" },
        { "REFERENCE", "Programming", Difficulty::Hard, "Alias bound permanently to an existing variable" },
        { "NAMESPACE", "Programming", Difficulty::Hard, "Named scope such as std preventing identifier clashes" },
        { "EXCEPTION", "Programming", Difficulty::Hard, "Runtime error signal caught with try and catch" },
        // Algorithms
        { "SORT", "Algorithms", Difficulty::Easy, "Process of arranging data into a chosen order" },
        { "SWAP", "Algorithms", Difficulty::Easy, "Exchanging the values of two variables" },
        { "PATH", "Algorithms", Difficulty::Easy, "Sequence of connected vertices and edges in a graph" },
        { "SEARCH", "Algorithms", Difficulty::Easy, "Algorithm that locates a target value or returns -1" },
        { "BUBBLE", "Algorithms", Difficulty::Medium, "Simple sort that compares and swaps adjacent neighbors" },
        { "BINARY", "Algorithms", Difficulty::Medium, "O(log n) search that halves a sorted interval each step" },
        { "LINEAR", "Algorithms", Difficulty::Medium, "Sequential scan suitable for unsorted arrays" },
        { "GREEDY", "Algorithms", Difficulty::Medium, "Strategy that picks the locally optimal step first" },
        { "DIJKSTRA", "Algorithms", Difficulty::Hard, "Shortest-path algorithm for non-negative edge weights" },
        { "RECURSION", "Algorithms", Difficulty::Hard, "Technique where a function calls itself toward a base case" },
        { "MERGESORT", "Algorithms", Difficulty::Hard, "Stable O(n log n) divide-and-conquer sorting algorithm" },
        { "INSERTION", "Algorithms", Difficulty::Hard, "Stable sort that shifts larger items right before placing key" },
        // Data Structures
        { "NODE", "Data Structures", Difficulty::Easy, "Building block holding data and links in lists or trees" },
        { "TREE", "Data Structures", Difficulty::Easy, "Connected acyclic graph organized in a hierarchy" },
        { "ROOT", "Data Structures", Difficulty::Easy, "Topmost vertex of a tree with no parent" },
        { "LEAF", "Data Structures", Difficulty::Easy, "Tree node that has no child nodes" },
        { "STACK", "Data Structures", Difficulty::Medium, "LIFO data structure supporting push, pop, and top" },
        { "QUEUE", "Data Structures", Difficulty::Medium, "FIFO data structure adding at rear and removing at front" },
        { "GRAPH", "Data Structures", Difficulty::Medium, "Structure G = (V, E) modeling arbitrary connections" },
        { "VECTOR", "Data Structures", Difficulty::Medium, "Resizable dynamic array from the C++ standard library" },
        { "BUCKET", "Data Structures", Difficulty::Medium, "Indexed slot inside a hash table's underlying array" },
        { "MATRIX", "Data Structures", Difficulty::Medium, "Two-dimensional grid representing rows and columns" },
        { "COLLISION", "Data Structures", Difficulty::Hard, "Event where two distinct keys hash to the same bucket" },
        { "HASHTABLE", "Data Structures", Difficulty::Hard, "Associative key-value table with average O(1) lookup" },
        { "ADJACENCY", "Data Structures", Difficulty::Hard, "List or matrix encoding which graph vertices connect" },
        // Countries
        { "JAPAN", "Countries", Difficulty::Easy, "Island nation in East Asia famous for Tokyo" },
        { "ITALY", "Countries", Difficulty::Easy, "Boot-shaped European country with capital Rome" },
        { "SPAIN", "Countries", Difficulty::Easy, "Iberian nation whose capital is Madrid" },
        { "BRAZIL", "Countries", Difficulty::Medium, "Largest country in South America" },
        { "CANADA", "Countries", Difficulty::Medium, "North American country with a maple leaf flag" },
        { "NORWAY", "Countries", Difficulty::Medium, "Scandinavian nation known for deep coastal fjords" },
        { "KAZAKHSTAN", "Countries", Difficulty::Hard, "World's largest landlocked nation in Central Asia" },
        { "SWITZERLAND", "Countries", Difficulty::Hard, "Alpine federation famous for precision engineering" },
        { "PORTUGAL", "Countries", Difficulty::Hard, "Westernmost country of mainland Europe, capital Lisbon" }
    };
}

void GameEngine::WriteDefaultWordsFile(const std::string& path) const {
    std::ofstream out(path);
    if (!out.is_open()) {
        return;
    }
    out << "word,category,difficulty,hint\n";
    for (const WordEntry& entry : wordBank_) {
        out << entry.word << ','
            << entry.category << ','
            << DifficultyToString(entry.difficulty) << ','
            << entry.hint << '\n';
    }
    out.close();
}

void GameEngine::LoadWords() {
    wordBank_.clear();
    currentWordPtr_ = nullptr;
    std::string path = ResolvePath("data\\words.csv");
    std::ifstream file(path);
    if (!file.is_open()) {
        SeedDefaultWords();
        WriteDefaultWordsFile(path);
        return;
    }

    std::string line;
    std::getline(file, line); // Skip CSV header row.
    while (std::getline(file, line)) { // Read condition in while avoids EOF duplication bug (Lecture 10).
        if (Trim(line).empty()) {
            continue;
        }
        std::stringstream row(line);
        std::string word, category, diffText, hint;
        if (!std::getline(row, word, ',')) continue;
        if (!std::getline(row, category, ',')) continue;
        if (!std::getline(row, diffText, ',')) continue;
        std::getline(row, hint);

        word = ToUpperAscii(Trim(word));
        category = Trim(category);
        hint = Trim(hint);
        bool validLetters = word.size() >= 3 && word.size() <= 16;
        for (char ch : word) {
            if (ch < 'A' || ch > 'Z') {
                validLetters = false;
                break;
            }
        }
        if (validLetters && !category.empty()) {
            wordBank_.push_back({ word, category, StringToDifficulty(diffText), hint.empty() ? "Think about the category." : hint });
        }
    }
    file.close();

    if (wordBank_.empty()) {
        SeedDefaultWords();
        WriteDefaultWordsFile(path);
    }
}

void GameEngine::LoadSettings() {
    settings_ = GameSettings{};
    std::string path = ResolvePath("data\\settings.txt");
    std::ifstream file(path);
    if (!file.is_open()) {
        SaveSettings(settings_);
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::size_t eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        std::string key = ToLowerAscii(Trim(line.substr(0, eq)));
        std::string value = Trim(line.substr(eq + 1));
        if (key == "difficulty") {
            settings_.difficulty = StringToDifficulty(value);
        } else if (key == "category" && !value.empty()) {
            settings_.category = value;
        } else if (key == "sound") {
            settings_.soundEnabled = (value == "1" || ToLowerAscii(value) == "true");
        } else if (key == "timer") {
            settings_.timerEnabled = (value == "1" || ToLowerAscii(value) == "true");
        } else if (key == "player" && !value.empty()) {
            settings_.defaultPlayerName = SanitizeCsvField(value);
        }
    }
    file.close();
}

void GameEngine::SaveSettings(const GameSettings& newSettings) {
    settings_ = newSettings;
    settings_.defaultPlayerName = SanitizeCsvField(settings_.defaultPlayerName);
    std::string path = ResolvePath("data\\settings.txt");
    std::ofstream file(path);
    if (!file.is_open()) {
        return;
    }
    file << "difficulty=" << DifficultyToString(settings_.difficulty) << '\n';
    file << "category=" << settings_.category << '\n';
    file << "sound=" << (settings_.soundEnabled ? "1" : "0") << '\n';
    file << "timer=" << (settings_.timerEnabled ? "1" : "0") << '\n';
    file << "player=" << settings_.defaultPlayerName << '\n';
    file.close();
    AppendLog("Settings updated: difficulty=" + DifficultyToString(settings_.difficulty) +
              ", category=" + settings_.category);
}

void GameEngine::LoadRecords() {
    records_.clear();
    std::string path = ResolvePath("data\\records.csv");
    std::ifstream file(path);
    if (!file.is_open()) {
        RebuildCategoryWinsMap();
        return;
    }

    std::string line;
    std::getline(file, line); // Skip CSV header.
    while (std::getline(file, line)) {
        if (Trim(line).empty()) {
            continue;
        }
        std::stringstream row(line);
        std::string name, scoreTxt, diffTxt, wonTxt, errTxt, timeTxt, accTxt, word;
        if (!std::getline(row, name, ',')) continue;
        if (!std::getline(row, scoreTxt, ',')) continue;
        if (!std::getline(row, diffTxt, ',')) continue;
        if (!std::getline(row, wonTxt, ',')) continue;
        if (!std::getline(row, errTxt, ',')) continue;
        if (!std::getline(row, timeTxt, ',')) continue;
        if (!std::getline(row, accTxt, ',')) continue;
        std::getline(row, word);

        try {
            PlayerRecord rec;
            rec.playerName = SanitizeCsvField(name);
            rec.score = std::max(0, std::stoi(Trim(scoreTxt)));
            rec.difficulty = DifficultyToString(StringToDifficulty(diffTxt));
            std::string wLow = ToLowerAscii(Trim(wonTxt));
            rec.won = (wLow == "win" || wLow == "1" || wLow == "true");
            rec.errors = std::max(0, std::stoi(Trim(errTxt)));
            rec.elapsedSec = std::max(0, std::stoi(Trim(timeTxt)));
            rec.accuracy = std::stod(Trim(accTxt));
            if (rec.accuracy < 0.0) rec.accuracy = 0.0;
            if (rec.accuracy > 100.0) rec.accuracy = 100.0;
            rec.word = ToUpperAscii(Trim(word));
            records_.push_back(rec);
        } catch (...) {
            // Gracefully skip corrupted CSV rows (Section 8.3).
            continue;
        }
    }
    file.close();
    RebuildCategoryWinsMap();
}

void GameEngine::SaveResult() {
    if (resultSaved_ || currentWordPtr_ == nullptr) {
        return;
    }
    resultSaved_ = true;

    PlayerRecord rec;
    rec.playerName = SanitizeCsvField(playerName_);
    rec.score = score_;
    rec.difficulty = DifficultyToString(settings_.difficulty);
    rec.won = (state_ == GameState::Victory);
    rec.errors = errors_;
    rec.elapsedSec = elapsedTimeSec_;
    rec.accuracy = GetAccuracy();
    rec.word = currentWordPtr_->word;

    isNewBestScore_ = rec.won && (rec.score > binaryStats_.bestScore);
    binaryStats_.totalGames += 1;
    if (rec.won) {
        binaryStats_.totalWins += 1;
        solvedWordsTree_.Insert(rec.word);
    }
    if (rec.score > binaryStats_.bestScore) {
        binaryStats_.bestScore = rec.score;
    }
    SaveBinaryStats();

    records_.push_back(rec);
    RebuildCategoryWinsMap();

    std::string path = ResolvePath("data\\records.csv");
    std::ofstream out(path);
    if (out.is_open()) {
        out << "player,score,difficulty,result,errors,time_sec,accuracy,word\n";
        out << std::fixed << std::setprecision(1);
        for (const PlayerRecord& r : records_) {
            out << SanitizeCsvField(r.playerName) << ','
                << r.score << ','
                << r.difficulty << ','
                << (r.won ? "Win" : "Loss") << ','
                << r.errors << ','
                << r.elapsedSec << ','
                << r.accuracy << ','
                << r.word << '\n';
        }
        out.close();
    }

    AppendLog("Round finished | player=" + rec.playerName +
              " | word=" + rec.word +
              " | outcome=" + (rec.won ? "VICTORY" : "DEFEAT") +
              " | score=" + std::to_string(rec.score));
}

void GameEngine::ClearRecords() {
    records_.clear();
    categoryWins_.clear();
    binaryStats_ = BinaryStats{};
    SaveBinaryStats();
    std::string path = ResolvePath("data\\records.csv");
    std::ofstream out(path);
    if (out.is_open()) {
        out << "player,score,difficulty,result,errors,time_sec,accuracy,word\n";
        out.close();
    }
    AppendLog("Leaderboard and binary stats cleared by user.");
}

void GameEngine::AppendLog(const std::string& message) const {
    std::string path = ResolvePath("data\\game.log");
    std::ofstream log(path, std::ios::app); // Append mode preserves history (Lecture 10).
    if (!log.is_open()) {
        return;
    }
    std::time_t now = std::time(nullptr);
    std::tm localTm{};
    localtime_s(&localTm, &now);
    log << '[' << std::put_time(&localTm, "%Y-%m-%d %H:%M:%S") << "] " << message << '\n';
    log.close();
}

void GameEngine::LoadBinaryStats() {
    binaryStats_ = BinaryStats{};
    std::string path = ResolvePath("data\\stats.bin");
    std::ifstream in(path, std::ios::binary);
    if (in.is_open()) {
        BinaryStats loaded{};
        in.read(reinterpret_cast<char*>(&loaded), sizeof(BinaryStats));
        if (in.gcount() == static_cast<std::streamsize>(sizeof(BinaryStats)) &&
            loaded.totalGames >= 0 && loaded.totalWins >= 0 && loaded.totalWins <= loaded.totalGames &&
            loaded.bestScore >= 0) {
            binaryStats_ = loaded;
            in.close();
            return;
        }
        in.close();
    }
    // Reconstruct stats from loaded records if binary file is absent or damaged.
    for (const PlayerRecord& r : records_) {
        binaryStats_.totalGames += 1;
        if (r.won) binaryStats_.totalWins += 1;
        if (r.score > binaryStats_.bestScore) binaryStats_.bestScore = r.score;
    }
    SaveBinaryStats();
}

void GameEngine::SaveBinaryStats() const {
    std::string path = ResolvePath("data\\stats.bin");
    std::ofstream out(path, std::ios::binary);
    if (!out.is_open()) {
        return;
    }
    out.write(reinterpret_cast<const char*>(&binaryStats_), sizeof(BinaryStats));
    out.close();
}

bool GameEngine::ExportRecordsReport(const std::string& filePath) const {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        return false;
    }
    RecordsStats st = ComputeRecordsStats();
    int comparisons = 0;
    std::vector<PlayerRecord> sorted = GetSortedRecords(SortMethod::MergeAccuracyDesc, comparisons);
    BubbleSortRecordsByScoreDesc(sorted);

    out << "==============================================================\n";
    out << "            HANGMAN: ALGORITHMIC EDITION - REPORT             \n";
    out << "==============================================================\n";
    out << std::fixed << std::setprecision(1);
    out << "Total Records : " << st.count << '\n';
    out << "Total Wins    : " << st.wins << '\n';
    out << "Best Score    : " << st.maxScore << '\n';
    out << "Lowest Score  : " << st.minScore << '\n';
    out << "Average Score : " << st.averageScore << "\n\n";
    out << std::left << std::setw(5) << "#"
        << std::setw(16) << "Player"
        << std::setw(8) << "Score"
        << std::setw(10) << "Level"
        << std::setw(8) << "Result"
        << std::setw(8) << "Time(s)"
        << std::setw(8) << "Acc(%)"
        << "Word\n";
    out << "--------------------------------------------------------------\n";
    for (std::size_t i = 0; i < sorted.size(); ++i) {
        const auto& r = sorted[i];
        out << std::left << std::setw(5) << (i + 1)
            << std::setw(16) << r.playerName
            << std::setw(8) << r.score
            << std::setw(10) << r.difficulty
            << std::setw(8) << (r.won ? "Win" : "Loss")
            << std::setw(8) << r.elapsedSec
            << std::setw(8) << r.accuracy
            << r.word << '\n';
    }
    out.close();
    return true;
}

long long GameEngine::GetFileSizeBytes(const std::string& relativeOrFullPath) const {
    std::ifstream file(ResolvePath(relativeOrFullPath), std::ios::binary);
    if (!file.is_open()) {
        return 0;
    }
    file.seekg(0, std::ios::end);
    std::streampos size = file.tellg();
    file.seekg(0, std::ios::beg);
    return (size >= 0) ? static_cast<long long>(size) : 0;
}

int GameEngine::PickRandomWordIndex() {
    std::vector<int> matching;
    for (int i = 0; i < static_cast<int>(wordBank_.size()); ++i) {
        bool catMatch = (settings_.category == "All" || wordBank_[static_cast<std::size_t>(i)].category == settings_.category);
        bool diffMatch = (wordBank_[static_cast<std::size_t>(i)].difficulty == settings_.difficulty);
        if (catMatch && diffMatch) {
            matching.push_back(i);
        }
    }
    // Relax difficulty filter before falling back to the full bank so StartGame never fails.
    if (matching.empty()) {
        for (int i = 0; i < static_cast<int>(wordBank_.size()); ++i) {
            if (settings_.category == "All" || wordBank_[static_cast<std::size_t>(i)].category == settings_.category) {
                matching.push_back(i);
            }
        }
    }
    if (matching.empty()) {
        for (int i = 0; i < static_cast<int>(wordBank_.size()); ++i) {
            matching.push_back(i);
        }
    }
    if (matching.empty()) {
        return -1;
    }

    static std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)) ^ std::random_device{}());
    std::uniform_int_distribution<std::size_t> dist(0, matching.size() - 1);

    int chosen = matching[0];
    int attempts = 0;
    // do-while guarantees at least one draw while avoiding repeating the previous word (Lecture 3).
    do {
        chosen = matching[dist(rng)];
        ++attempts;
    } while (matching.size() > 1 && chosen == lastWordIndex_ && attempts < 10);

    lastWordIndex_ = chosen;
    return chosen;
}

void GameEngine::PopulateHintQueue() {
    hintQueue_.Clear();
    if (currentWordPtr_ == nullptr) {
        return;
    }
    const std::string& w = currentWordPtr_->word;
    int vowelCount = 0;
    const std::string vowels = "AEIOU";
    for (char ch : w) {
        if (vowels.find(ch) != std::string::npos) {
            ++vowelCount;
        }
    }
    hintQueue_.Enqueue("Topic: " + currentWordPtr_->category + " | Length: " +
                       std::to_string(w.length()) + " letters (" + std::to_string(vowelCount) + " vowels)");
    hintQueue_.Enqueue("Clue: " + currentWordPtr_->hint);
    hintQueue_.Enqueue(std::string("Starts with '") + w.front() + "' and ends with '" + w.back() + "'");
    hintQueue_.Enqueue("REVEAL_LETTER");
}

void GameEngine::StartGame(const std::string& playerName) {
    if (wordBank_.empty()) {
        LoadWords();
    }
    playerName_ = SanitizeCsvField(playerName.empty() ? settings_.defaultPlayerName : playerName);
    settings_.defaultPlayerName = playerName_;

    int idx = PickRandomWordIndex();
    currentWordPtr_ = (idx >= 0) ? &wordBank_[static_cast<std::size_t>(idx)] : nullptr;

    ResetGame();
}

void GameEngine::ResetGame() {
    int diffIdx = static_cast<int>(settings_.difficulty);
    if (diffIdx < 0 || diffIdx > 2) {
        diffIdx = 1;
    }
    maxErrors_ = DIFFICULTY_MAX_ERRORS[diffIdx];
    remainingTimeSec_ = DIFFICULTY_TIME_LIMIT[diffIdx];
    elapsedTimeSec_ = 0;
    score_ = 0;
    errors_ = 0;
    correctGuesses_ = 0;
    totalGuesses_ = 0;
    streak_ = 0;
    hintsUsed_ = 0;
    remainingUndos_ = MAX_UNDOS_PER_ROUND;
    resultSaved_ = false;
    isNewBestScore_ = false;
    timedOut_ = false;

    for (int i = 0; i < 26; ++i) {
        letterUsed_[i] = false;
    }
    moveStack_.Clear();
    letterTable_.Clear();
    ClearMoveLog();

    if (currentWordPtr_ != nullptr) {
        maskedWord_.assign(currentWordPtr_->word.length(), '_');
        PopulateHintQueue();
        state_ = GameState::Playing;
        lastFeedback_ = "Guess the " + std::to_string(currentWordPtr_->word.length()) +
                        "-letter word in \"" + currentWordPtr_->category + "\".";
        AppendMoveLog("Started round (" + DifficultyToString(settings_.difficulty) + ", " +
                      currentWordPtr_->category + ")");
    } else {
        maskedWord_.clear();
        state_ = GameState::MainMenu;
        lastFeedback_ = "Word dictionary is empty.";
    }
}

void GameEngine::ReturnToMenu() {
    state_ = GameState::MainMenu;
}

void GameEngine::TogglePause() {
    if (state_ == GameState::Playing) {
        state_ = GameState::Paused;
        lastFeedback_ = "Game paused. Click Resume to continue.";
    } else if (state_ == GameState::Paused) {
        state_ = GameState::Playing;
        lastFeedback_ = "Game resumed. Pick your next letter!";
    }
}

void GameEngine::UpdateTimerTick() {
    if (state_ != GameState::Playing) {
        return;
    }
    ++elapsedTimeSec_;
    if (settings_.timerEnabled) {
        if (remainingTimeSec_ > 0) {
            --remainingTimeSec_;
        }
        if (remainingTimeSec_ <= 0) {
            timedOut_ = true;
            lastFeedback_ = "Time expired! Better luck next round.";
            CheckGameOver();
        }
    }
}

void GameEngine::CalculateScore(bool isHit, int revealedCount) {
    int diffIdx = static_cast<int>(settings_.difficulty);
    double multiplier = DIFFICULTY_MULTIPLIER[diffIdx];
    if (isHit) {
        int rawGain = revealedCount * BASE_LETTER_POINTS + (streak_ - 1) * STREAK_BONUS_POINTS;
        int weightedGain = static_cast<int>(std::round(rawGain * multiplier));
        ApplyScoreDelta(&score_, weightedGain);
    } else {
        ApplyScoreDelta(&score_, -WRONG_LETTER_PENALTY);
    }
}

GuessOutcome GameEngine::ProcessGuess(char rawLetter) {
    if (state_ != GameState::Playing || currentWordPtr_ == nullptr) {
        return GuessOutcome::NotPlaying;
    }
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(rawLetter)));
    if (upper < 'A' || upper > 'Z') {
        lastFeedback_ = "Please enter an English letter from A to Z.";
        return GuessOutcome::InvalidChar;
    }

    int existingStatus = 0;
    std::string key(1, upper);
    if (letterTable_.Find(key, existingStatus)) { // O(1) average duplicate check via hash table.
        lastFeedback_ = std::string("Letter '") + upper + "' was already tried.";
        return GuessOutcome::AlreadyUsed;
    }

    // Save snapshot onto LIFO stack before mutating state so player can Undo.
    MoveSnapshot snap;
    snap.maskedWord = maskedWord_;
    snap.score = score_;
    snap.errors = errors_;
    snap.correctGuesses = correctGuesses_;
    snap.totalGuesses = totalGuesses_;
    snap.streak = streak_;
    snap.letter = upper;
    for (int i = 0; i < 26; ++i) {
        snap.letterUsed[i] = letterUsed_[i];
    }
    moveStack_.Push(snap);

    int alphaIdx = upper - 'A';
    letterUsed_[alphaIdx] = true;
    ++totalGuesses_;

    const std::string& secret = currentWordPtr_->word;
    int revealed = 0;
    for (std::size_t i = 0; i < secret.length(); ++i) {
        if (secret[i] == upper && maskedWord_[i] == '_') {
            maskedWord_[i] = upper;
            ++revealed;
        }
    }

    GuessOutcome outcome = GuessOutcome::Wrong;
    if (revealed > 0) {
        letterTable_.Insert(key, 1);
        ++correctGuesses_;
        ++streak_;
        CalculateScore(true, revealed);
        lastFeedback_ = std::string("Nice! Letter '") + upper + "' appears " +
                        std::to_string(revealed) + (revealed == 1 ? " time." : " times.") +
                        (streak_ >= 2 ? " Streak x" + std::to_string(streak_) + "!" : "");
        AppendMoveLog(std::string("'") + upper + "' HIT (+" + std::to_string(revealed) + ")");
        outcome = GuessOutcome::Correct;
    } else {
        letterTable_.Insert(key, -1);
        ++errors_;
        streak_ = 0;
        CalculateScore(false, 0);
        lastFeedback_ = std::string("Miss! '") + upper + "' is not in the word. (" +
                        std::to_string(maxErrors_ - errors_) + " left)";
        AppendMoveLog(std::string("'") + upper + "' MISS (" + std::to_string(errors_) + "/" + std::to_string(maxErrors_) + ")");
        outcome = GuessOutcome::Wrong;
    }

    CheckGameOver();
    return outcome;
}

bool GameEngine::UseHint(std::string& outHint) {
    if (state_ != GameState::Playing || currentWordPtr_ == nullptr) {
        outHint = "Hints are available only during active play.";
        return false;
    }
    std::string nextHint;
    if (!hintQueue_.Dequeue(nextHint)) { // FIFO extraction from circular HintQueue.
        outHint = "No hints left in the queue for this round.";
        lastFeedback_ = outHint;
        return false;
    }

    ++hintsUsed_;
    ApplyScoreDelta(&score_, -HINT_PENALTY);

    if (nextHint == "REVEAL_LETTER") {
        const std::string& secret = currentWordPtr_->word;
        char revealChar = '\0';
        for (std::size_t i = 0; i < secret.length(); ++i) {
            if (maskedWord_[i] == '_') {
                revealChar = secret[i];
                break;
            }
        }
        if (revealChar != '\0') {
            letterUsed_[revealChar - 'A'] = true;
            letterTable_.Insert(std::string(1, revealChar), 1);
            for (std::size_t i = 0; i < secret.length(); ++i) {
                if (secret[i] == revealChar) {
                    maskedWord_[i] = revealChar;
                }
            }
            outHint = std::string("Bonus reveal: letter '") + revealChar + "' unlocked! (-" + std::to_string(HINT_PENALTY) + " pts)";
            AppendMoveLog(std::string("Hint revealed '") + revealChar + "'");
            lastFeedback_ = outHint;
            CheckGameOver();
            return true;
        }
        outHint = "All letters are already visible.";
        lastFeedback_ = outHint;
        return false;
    }

    outHint = nextHint + "  (-" + std::to_string(HINT_PENALTY) + " pts)";
    lastFeedback_ = "Hint dequeued from FIFO queue (-" + std::to_string(HINT_PENALTY) + " pts).";
    AppendMoveLog("Hint #" + std::to_string(hintsUsed_) + " used");
    return true;
}

bool GameEngine::UndoLastMove(std::string& outMessage) {
    if (state_ != GameState::Playing) {
        outMessage = "Undo is only available while playing.";
        return false;
    }
    if (remainingUndos_ <= 0) {
        outMessage = "Undo limit reached (max " + std::to_string(MAX_UNDOS_PER_ROUND) + " per round).";
        lastFeedback_ = outMessage;
        return false;
    }
    MoveSnapshot snap;
    if (!moveStack_.Pop(snap)) { // LIFO restore from custom array stack.
        outMessage = "Move stack is empty — nothing to undo.";
        lastFeedback_ = outMessage;
        return false;
    }

    maskedWord_ = snap.maskedWord;
    score_ = snap.score;
    errors_ = snap.errors;
    correctGuesses_ = snap.correctGuesses;
    totalGuesses_ = snap.totalGuesses;
    streak_ = snap.streak;
    for (int i = 0; i < 26; ++i) {
        letterUsed_[i] = snap.letterUsed[i];
    }
    letterTable_.Remove(std::string(1, snap.letter));
    --remainingUndos_;
    ApplyScoreDelta(&score_, -UNDO_PENALTY);

    outMessage = std::string("Undid letter '") + snap.letter + "' via LIFO Stack (-" +
                 std::to_string(UNDO_PENALTY) + " pts).";
    lastFeedback_ = outMessage;
    AppendMoveLog(std::string("Undo '") + snap.letter + "'");
    return true;
}

void GameEngine::CheckGameOver() {
    if (state_ != GameState::Playing || currentWordPtr_ == nullptr) {
        return;
    }
    int hiddenLeft = CountRemainingLettersRec(maskedWord_, static_cast<int>(maskedWord_.length()));
    if (hiddenLeft == 0) {
        state_ = GameState::Victory;
        int timeBonus = settings_.timerEnabled ? (remainingTimeSec_ * 2) : 40;
        int lifeBonus = (maxErrors_ - errors_) * 30;
        ApplyScoreDelta(&score_, timeBonus + lifeBonus);
        lastFeedback_ = "Victory! Word solved with +" + std::to_string(timeBonus + lifeBonus) + " completion bonus!";
        AppendMoveLog("VICTORY! Final score: " + std::to_string(score_));
        SaveResult();
    } else if (errors_ >= maxErrors_ || (settings_.timerEnabled && remainingTimeSec_ <= 0)) {
        state_ = GameState::Defeat;
        if (!timedOut_) {
            lastFeedback_ = "Game over! The secret word was " + currentWordPtr_->word + ".";
        }
        AppendMoveLog("DEFEAT. Word was " + currentWordPtr_->word);
        SaveResult();
    }
}

void GameEngine::AppendMoveLog(const std::string& text) {
    LogNode* node = new LogNode{ text, nullptr };
    if (logHead_ == nullptr) {
        logHead_ = node;
        logTail_ = node;
    } else {
        logTail_->next = node;
        logTail_ = node;
    }
}

void GameEngine::ClearMoveLog() {
    LogNode* current = logHead_;
    while (current != nullptr) {
        LogNode* next = current->next;
        delete current;
        current = next;
    }
    logHead_ = nullptr;
    logTail_ = nullptr;
}

void GameEngine::FormatMoveLogRec(const LogNode* node, int index, std::string& outText) {
    if (node == nullptr) {
        return; // Base case: end of singly linked list.
    }
    if (index > 1) {
        outText += "  |  ";
    }
    outText += std::to_string(index) + ". " + node->entry;
    FormatMoveLogRec(node->next, index + 1, outText);
}

void GameEngine::RebuildCategoryWinsMap() {
    categoryWins_.clear();
    for (const PlayerRecord& rec : records_) {
        if (!rec.won) continue;
        std::string cat = "Other";
        for (const WordEntry& w : wordBank_) {
            if (w.word == rec.word) {
                cat = w.category;
                break;
            }
        }
        categoryWins_[cat] += 1;
    }
}

// -------------------- Sorting Algorithms (Lectures 8 & 9) --------------------

int GameEngine::BubbleSortRecordsByScoreDesc(std::vector<PlayerRecord>& list) {
    int comparisons = 0;
    int n = static_cast<int>(list.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            ++comparisons;
            std::size_t idx = static_cast<std::size_t>(j);
            if (list[idx].score < list[idx + 1].score) {
                std::swap(list[idx], list[idx + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break; // Early exit optimization when already sorted (Lecture 8).
        }
    }
    return comparisons;
}

int GameEngine::InsertionSortRecordsByNameAsc(std::vector<PlayerRecord>& list) {
    int comparisons = 0;
    int n = static_cast<int>(list.size());
    for (int i = 1; i < n; ++i) {
        PlayerRecord key = list[static_cast<std::size_t>(i)];
        std::string keyLow = ToLowerAscii(key.playerName);
        int j = i - 1;
        while (j >= 0) {
            ++comparisons;
            if (ToLowerAscii(list[static_cast<std::size_t>(j)].playerName) > keyLow) {
                list[static_cast<std::size_t>(j + 1)] = list[static_cast<std::size_t>(j)];
                --j;
            } else {
                break;
            }
        }
        list[static_cast<std::size_t>(j + 1)] = key;
    }
    return comparisons;
}

int GameEngine::SelectionSortRecordsByTimeAsc(std::vector<PlayerRecord>& list) {
    int comparisons = 0;
    int n = static_cast<int>(list.size());
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            ++comparisons;
            if (list[static_cast<std::size_t>(j)].elapsedSec < list[static_cast<std::size_t>(minIndex)].elapsedSec) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            std::swap(list[static_cast<std::size_t>(i)], list[static_cast<std::size_t>(minIndex)]);
        }
    }
    return comparisons;
}

void GameEngine::MergeByAccuracy(std::vector<PlayerRecord>& list, int left, int mid, int right, int& comparisons) {
    std::vector<PlayerRecord> temp;
    temp.reserve(static_cast<std::size_t>(right - left + 1));
    int i = left;
    int j = mid + 1;
    while (i <= mid && j <= right) {
        ++comparisons;
        if (list[static_cast<std::size_t>(i)].accuracy >= list[static_cast<std::size_t>(j)].accuracy) {
            temp.push_back(list[static_cast<std::size_t>(i++)]); // >= preserves stability.
        } else {
            temp.push_back(list[static_cast<std::size_t>(j++)]);
        }
    }
    while (i <= mid) {
        temp.push_back(list[static_cast<std::size_t>(i++)]);
    }
    while (j <= right) {
        temp.push_back(list[static_cast<std::size_t>(j++)]);
    }
    for (int k = 0; k < static_cast<int>(temp.size()); ++k) {
        list[static_cast<std::size_t>(left + k)] = temp[static_cast<std::size_t>(k)];
    }
}

void GameEngine::MergeSortRec(std::vector<PlayerRecord>& list, int left, int right, int& comparisons) {
    if (left >= right) {
        return; // Base case: single-element range is already sorted.
    }
    int mid = left + (right - left) / 2;
    MergeSortRec(list, left, mid, comparisons);
    MergeSortRec(list, mid + 1, right, comparisons);
    MergeByAccuracy(list, left, mid, right, comparisons);
}

int GameEngine::MergeSortRecordsByAccuracyDesc(std::vector<PlayerRecord>& list) {
    int comparisons = 0;
    if (list.size() > 1) {
        MergeSortRec(list, 0, static_cast<int>(list.size()) - 1, comparisons);
    }
    return comparisons;
}

int GameEngine::ShellSortRecordsByScoreDesc(std::vector<PlayerRecord>& list) {
    int comparisons = 0;
    int n = static_cast<int>(list.size());
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            PlayerRecord value = list[static_cast<std::size_t>(i)];
            int j = i;
            while (j >= gap) {
                ++comparisons;
                if (list[static_cast<std::size_t>(j - gap)].score < value.score) {
                    list[static_cast<std::size_t>(j)] = list[static_cast<std::size_t>(j - gap)];
                    j -= gap;
                } else {
                    break;
                }
            }
            list[static_cast<std::size_t>(j)] = value;
        }
    }
    return comparisons;
}

std::vector<PlayerRecord> GameEngine::GetSortedRecords(SortMethod method, int& outComparisons) const {
    std::vector<PlayerRecord> copy = records_;
    switch (method) {
    case SortMethod::BubbleScoreDesc:
        outComparisons = BubbleSortRecordsByScoreDesc(copy);
        break;
    case SortMethod::InsertionNameAsc:
        outComparisons = InsertionSortRecordsByNameAsc(copy);
        break;
    case SortMethod::SelectionTimeAsc:
        outComparisons = SelectionSortRecordsByTimeAsc(copy);
        break;
    case SortMethod::MergeAccuracyDesc:
        outComparisons = MergeSortRecordsByAccuracyDesc(copy);
        break;
    case SortMethod::ShellScoreDesc:
        outComparisons = ShellSortRecordsByScoreDesc(copy);
        break;
    default:
        outComparisons = BubbleSortRecordsByScoreDesc(copy);
        break;
    }
    return copy;
}

// -------------------- Searching Algorithms (Lecture 7) --------------------

int GameEngine::LinearSearchRecordsByName(
    const std::vector<PlayerRecord>& list,
    const std::string& query,
    std::vector<int>& outMatchingIndices,
    int& outComparisons) {
    outMatchingIndices.clear();
    outComparisons = 0;
    std::string needle = ToLowerAscii(Trim(query));
    if (needle.empty()) {
        for (int i = 0; i < static_cast<int>(list.size()); ++i) {
            outMatchingIndices.push_back(i);
        }
        return list.empty() ? -1 : 0;
    }
    for (int i = 0; i < static_cast<int>(list.size()); ++i) {
        ++outComparisons;
        if (ToLowerAscii(list[static_cast<std::size_t>(i)].playerName).find(needle) != std::string::npos) {
            outMatchingIndices.push_back(i);
        }
    }
    return outMatchingIndices.empty() ? -1 : outMatchingIndices.front();
}

int GameEngine::BinarySearchRecordExact(
    const std::vector<PlayerRecord>& sortedByName,
    const std::string& exactName,
    int& outComparisons) {
    outComparisons = 0;
    std::string target = ToLowerAscii(Trim(exactName));
    if (target.empty() || sortedByName.empty()) {
        return -1;
    }
    int left = 0;
    int right = static_cast<int>(sortedByName.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2; // Prevents integer overflow (Lecture 7).
        std::string midName = ToLowerAscii(sortedByName[static_cast<std::size_t>(mid)].playerName);
        ++outComparisons;
        if (midName == target) {
            return mid;
        }
        if (midName < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

RecordsStats GameEngine::ComputeRecordsStats() const {
    RecordsStats st{};
    int n = static_cast<int>(records_.size());
    st.count = n;
    if (n == 0) {
        return st;
    }
    // Dynamic 1D array aggregation demonstrating new[] / delete[] lifecycle (Lectures 4 & 11).
    int* scores = new int[static_cast<std::size_t>(n)];
    for (int i = 0; i < n; ++i) {
        scores[i] = records_[static_cast<std::size_t>(i)].score;
        if (records_[static_cast<std::size_t>(i)].won) {
            ++st.wins;
        }
    }
    long long sum = scores[0];
    st.minScore = scores[0];
    st.maxScore = scores[0];
    for (int i = 1; i < n; ++i) {
        sum += scores[i];
        if (scores[i] > st.maxScore) st.maxScore = scores[i];
        if (scores[i] < st.minScore) st.minScore = scores[i];
    }
    st.averageScore = static_cast<double>(sum) / static_cast<double>(n);
    delete[] scores;
    return st;
}

// -------------------- Graph Algorithms (Lectures 13 & 14) --------------------

void GameEngine::BuildTopicGraph() {
    topicNodes_ = {
        "0: Countries (Warm-up)",
        "1: Programming (Core)",
        "2: Data Structures",
        "3: Algorithms",
        "4: Grand Mastery"
    };
    std::size_t n = topicNodes_.size();
    topicAdjList_.assign(n, {});
    topicWeightedGraph_.assign(n, {});

    auto addEdge = [&](int u, int v, long long difficultyCost) {
        topicAdjList_[static_cast<std::size_t>(u)].push_back(v);
        topicAdjList_[static_cast<std::size_t>(v)].push_back(u);
        topicWeightedGraph_[static_cast<std::size_t>(u)].push_back({ v, difficultyCost });
        topicWeightedGraph_[static_cast<std::size_t>(v)].push_back({ u, difficultyCost });
    };

    // Edge weights encode estimated learning/difficulty step cost (all non-negative for Dijkstra).
    addEdge(0, 1, 2);
    addEdge(0, 2, 5);
    addEdge(1, 2, 2);
    addEdge(1, 3, 6);
    addEdge(2, 3, 3);
    addEdge(2, 4, 8);
    addEdge(3, 4, 2);
}

std::string GameEngine::RunTopicBFS(int startNode) const {
    if (startNode < 0 || static_cast<std::size_t>(startNode) >= topicAdjList_.size()) {
        return "Invalid start node.";
    }
    std::vector<bool> visited(topicAdjList_.size(), false);
    std::queue<int> q;
    visited[static_cast<std::size_t>(startNode)] = true;
    q.push(startNode);

    std::ostringstream oss;
    bool first = true;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (!first) oss << " -> ";
        first = false;
        oss << topicNodes_[static_cast<std::size_t>(v)];
        for (int next : topicAdjList_[static_cast<std::size_t>(v)]) {
            if (!visited[static_cast<std::size_t>(next)]) {
                visited[static_cast<std::size_t>(next)] = true;
                q.push(next);
            }
        }
    }
    return oss.str();
}

void GameEngine::DfsRec(const std::vector<std::vector<int>>& graph, int vertex, std::vector<bool>& visited, std::vector<int>& order) {
    visited[static_cast<std::size_t>(vertex)] = true;
    order.push_back(vertex);
    for (int next : graph[static_cast<std::size_t>(vertex)]) {
        if (!visited[static_cast<std::size_t>(next)]) {
            DfsRec(graph, next, visited, order);
        }
    }
}

std::string GameEngine::RunTopicDFS(int startNode) const {
    if (startNode < 0 || static_cast<std::size_t>(startNode) >= topicAdjList_.size()) {
        return "Invalid start node.";
    }
    std::vector<bool> visited(topicAdjList_.size(), false);
    std::vector<int> order;
    DfsRec(topicAdjList_, startNode, visited, order);

    std::ostringstream oss;
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i > 0) oss << " -> ";
        oss << topicNodes_[static_cast<std::size_t>(order[i])];
    }
    return oss.str();
}

std::string GameEngine::RunMasteryDijkstra(int startNode, int targetNode) const {
    std::size_t n = topicWeightedGraph_.size();
    if (startNode < 0 || targetNode < 0 ||
        static_cast<std::size_t>(startNode) >= n || static_cast<std::size_t>(targetNode) >= n) {
        return "Invalid vertex index.";
    }
    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> dist(n, INF);
    std::vector<int> parent(n, -1);

    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> minHeap;
    dist[static_cast<std::size_t>(startNode)] = 0;
    minHeap.push({ 0, startNode });

    while (!minHeap.empty()) {
        long long currentDist = minHeap.top().first;
        int u = minHeap.top().second;
        minHeap.pop();
        if (currentDist != dist[static_cast<std::size_t>(u)]) {
            continue; // Discard stale heap entry (Lecture 14).
        }
        for (const WeightedEdge& edge : topicWeightedGraph_[static_cast<std::size_t>(u)]) {
            if (edge.weight < 0) continue;
            long long candidate = currentDist + edge.weight;
            std::size_t v = static_cast<std::size_t>(edge.to);
            if (candidate < dist[v]) {
                dist[v] = candidate;
                parent[v] = u;
                minHeap.push({ candidate, edge.to });
            }
        }
    }

    if (dist[static_cast<std::size_t>(targetNode)] == INF) {
        return "Target node is unreachable.";
    }
    std::vector<int> path;
    for (int v = targetNode; v != -1; v = parent[static_cast<std::size_t>(v)]) {
        path.push_back(v);
    }
    std::reverse(path.begin(), path.end());

    std::ostringstream oss;
    oss << "Lowest difficulty cost = " << dist[static_cast<std::size_t>(targetNode)] << " | Route: ";
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i > 0) oss << " -> ";
        oss << topicNodes_[static_cast<std::size_t>(path[i])];
    }
    return oss.str();
}

std::vector<std::string> GameEngine::GetTopicGraphNodes() const {
    return topicNodes_;
}

std::string GameEngine::BuildAlgorithmsInspectorReport(int startTopicIdx) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "=== 1. POINTER & RECURSION STATE (Lectures 6 & 11) ===\r\n";
    oss << "  Active word pointer : " << (currentWordPtr_ != nullptr ? "VALID (bound)" : "nullptr (in menu)") << "\r\n";
    oss << "  Hidden letters (rec): " << CountRemainingLettersRec(maskedWord_, static_cast<int>(maskedWord_.length())) << "\r\n";
    oss << "  Move log (list rec) : " << GetMoveHistoryText() << "\r\n\r\n";

    oss << "=== 2. STACK & CIRCULAR QUEUE (Lecture 12) ===\r\n";
    oss << "  MoveStack (LIFO Undo)     : " << moveStack_.Size() << " snapshot(s), "
        << remainingUndos_ << "/" << MAX_UNDOS_PER_ROUND << " undos left\r\n";
    oss << "  HintQueue (FIFO Circular) : " << hintQueue_.Size() << " queued hint(s) remaining\r\n\r\n";

    oss << "=== 3. HASH TABLE & UNORDERED_MAP (Lecture 12) ===\r\n";
    oss << "  LetterHashTable : " << letterTable_.GetEntryCount() << " entries / "
        << letterTable_.GetBucketCount() << " buckets (load factor = " << letterTable_.GetLoadFactor() << ")\r\n";
    oss << letterTable_.DescribeBuckets();
    oss << "  Wins by Category (std::unordered_map): ";
    if (categoryWins_.empty()) {
        oss << "none yet";
    } else {
        bool first = true;
        for (const auto& kv : categoryWins_) {
            if (!first) oss << ", ";
            first = false;
            oss << kv.first << "=" << kv.second;
        }
    }
    oss << "\r\n\r\n";

    oss << "=== 4. BINARY SEARCH TREE - SOLVED SESSION WORDS (Lecture 13) ===\r\n";
    std::vector<std::string> bstWords = solvedWordsTree_.GetSortedWords();
    oss << "  Inorder traversal (" << bstWords.size() << " unique): ";
    if (bstWords.empty()) {
        oss << "(win a round to insert solved words)";
    } else {
        for (std::size_t i = 0; i < bstWords.size(); ++i) {
            if (i > 0) oss << ", ";
            oss << bstWords[i];
        }
    }
    oss << "\r\n\r\n";

    oss << "=== 5. TOPIC MASTERY GRAPH: BFS, DFS & DIJKSTRA (Lectures 13 & 14) ===\r\n";
    oss << "  BFS (queue)     : " << RunTopicBFS(startTopicIdx) << "\r\n";
    oss << "  DFS (recursive) : " << RunTopicDFS(startTopicIdx) << "\r\n";
    oss << "  Dijkstra -> 4   : " << RunMasteryDijkstra(startTopicIdx, 4) << "\r\n\r\n";

    oss << "=== 6. PERSISTENT FILES & BINARY I/O (Lecture 10) ===\r\n";
    oss << "  data/words.csv   : " << wordBank_.size() << " words (" << GetFileSizeBytes("data\\words.csv") << " bytes)\r\n";
    oss << "  data/records.csv : " << records_.size() << " records (" << GetFileSizeBytes("data\\records.csv") << " bytes)\r\n";
    oss << "  data/game.log    : " << GetFileSizeBytes("data\\game.log") << " bytes (ios::app)\r\n";
    oss << "  data/stats.bin   : " << GetFileSizeBytes("data\\stats.bin") << " bytes (ios::binary) -> "
        << "Games=" << binaryStats_.totalGames << ", Wins=" << binaryStats_.totalWins
        << ", Best=" << binaryStats_.bestScore << "\r\n";
    return oss.str();
}

// -------------------- State Getters --------------------

std::string GameEngine::GetSecretWord() const {
    return (currentWordPtr_ != nullptr) ? currentWordPtr_->word : "";
}

std::string GameEngine::GetCurrentCategory() const {
    return (currentWordPtr_ != nullptr) ? currentWordPtr_->category : settings_.category;
}

std::string GameEngine::GetCurrentHint() const {
    return (currentWordPtr_ != nullptr) ? currentWordPtr_->hint : "";
}

double GameEngine::GetAccuracy() const {
    if (totalGuesses_ == 0) {
        return 0.0;
    }
    return (static_cast<double>(correctGuesses_) * 100.0) / static_cast<double>(totalGuesses_);
}

std::string GameEngine::GetGrade() const {
    if (state_ != GameState::Victory) {
        return "F";
    }
    double acc = GetAccuracy();
    if (acc >= 90.0 && errors_ <= 1) return "S";
    else if (acc >= 80.0) return "A";
    else if (acc >= 65.0) return "B";
    else if (acc >= 50.0) return "C";
    else return "D";
}

int GameEngine::GetLetterStatus(char upperLetter) const {
    int status = 0;
    if (letterTable_.Find(std::string(1, upperLetter), status)) {
        return status;
    }
    return 0;
}

std::string GameEngine::GetWrongLettersText() const {
    std::string out;
    for (int i = 0; i < 26; ++i) {
        if (!letterUsed_[i]) continue;
        char ch = static_cast<char>('A' + i);
        if (GetLetterStatus(ch) == -1) {
            if (!out.empty()) out += ' ';
            out += ch;
        }
    }
    return out.empty() ? "None" : out;
}

std::string GameEngine::GetMoveHistoryText() const {
    if (logHead_ == nullptr) {
        return "No moves recorded yet.";
    }
    std::string out;
    FormatMoveLogRec(logHead_, 1, out);
    return out;
}

int GameEngine::GetWordCountForSettings() const {
    int count = 0;
    for (const WordEntry& w : wordBank_) {
        bool catMatch = (settings_.category == "All" || w.category == settings_.category);
        bool diffMatch = (w.difficulty == settings_.difficulty);
        if (catMatch && diffMatch) {
            ++count;
        }
    }
    return count;
}

std::vector<std::string> GameEngine::GetCategories() const {
    return { "All", "Programming", "Algorithms", "Data Structures", "Countries" };
}

} // namespace HangmanCore
