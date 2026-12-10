#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace HangmanCore {

// Finite game states required for clean screen and gameplay transitions (Section 6.1).
enum class GameState {
    MainMenu = 0,
    Playing = 1,
    Paused = 2,
    Victory = 3,
    Defeat = 4
};

// Difficulty levels controlling attempts, round countdown, and score multiplier.
enum class Difficulty {
    Easy = 0,
    Medium = 1,
    Hard = 2
};

// Result of evaluating a single letter guess.
enum class GuessOutcome {
    Correct = 0,
    Wrong = 1,
    AlreadyUsed = 2,
    InvalidChar = 3,
    NotPlaying = 4
};

// Supported leaderboard sorting algorithms (Lectures 8 & 9).
enum class SortMethod {
    BubbleScoreDesc = 0,
    InsertionNameAsc = 1,
    SelectionTimeAsc = 2,
    MergeAccuracyDesc = 3,
    ShellScoreDesc = 4
};

// Word bank entry loaded from data/words.csv.
struct WordEntry {
    std::string word;
    std::string category;
    Difficulty difficulty = Difficulty::Medium;
    std::string hint;
};

// Persistent player leaderboard row stored in data/records.csv.
struct PlayerRecord {
    std::string playerName;
    int score = 0;
    std::string difficulty;
    bool won = false;
    int errors = 0;
    int elapsedSec = 0;
    double accuracy = 0.0;
    std::string word;
};

// User-configurable settings persisted in data/settings.txt.
struct GameSettings {
    Difficulty difficulty = Difficulty::Medium;
    std::string category = "All";
    bool soundEnabled = true;
    bool timerEnabled = true;
    std::string defaultPlayerName = "Player1";
};

// Fixed-size POD structure for safe binary persistence in data/stats.bin (Lecture 10).
struct BinaryStats {
    int totalGames = 0;
    int totalWins = 0;
    int bestScore = 0;
};

// Aggregate leaderboard statistics computed over scores (Lecture 4).
struct RecordsStats {
    int count = 0;
    int maxScore = 0;
    int minScore = 0;
    double averageScore = 0.0;
    int wins = 0;
};

// Snapshot pushed onto MoveStack (LIFO) before each valid guess to support Undo.
struct MoveSnapshot {
    std::string maskedWord;
    int score = 0;
    int errors = 0;
    int correctGuesses = 0;
    int totalGuesses = 0;
    int streak = 0;
    char letter = '\0';
    bool letterUsed[26]{};
};

// Singly linked list node for per-round chronological move history (Lecture 11).
struct LogNode {
    std::string entry;
    LogNode* next = nullptr;
};

// Weighted directed/undirected adjacency-list edge for Dijkstra's algorithm (Lecture 14).
struct WeightedEdge {
    int to = 0;
    long long weight = 0;
};

// Fixed-capacity array-based LIFO stack (Lecture 12) used for Undo move history.
class MoveStack {
private:
    static const int CAPACITY = 32;
    MoveSnapshot data_[CAPACITY]{};
    int topIndex_ = -1;

public:
    bool Push(const MoveSnapshot& value);
    bool Pop(MoveSnapshot& removed);
    bool Empty() const;
    int Size() const;
    void Clear();
};

// Fixed-capacity circular-array FIFO queue (Lecture 12) used for progressive round hints.
class HintQueue {
private:
    static const int CAPACITY = 8;
    std::string data_[CAPACITY]{};
    int frontIndex_ = 0;
    int rearIndex_ = 0;
    int count_ = 0;

public:
    bool Enqueue(const std::string& value);
    bool Dequeue(std::string& removed);
    bool Empty() const;
    int Size() const;
    void Clear();
};

// Separate-chaining hash table (Lecture 12) mapping guessed letter keys to status (1 hit, -1 miss).
class LetterHashTable {
private:
    struct Entry {
        std::string key;
        int value = 0;
    };
    static const std::size_t BUCKET_COUNT = 13;
    std::vector<std::vector<Entry>> buckets_;
    std::size_t entryCount_ = 0;

    static std::size_t HashKey(const std::string& key, std::size_t bucketCount);

public:
    LetterHashTable();
    void Insert(const std::string& key, int value);
    bool Find(const std::string& key, int& outValue) const;
    bool Remove(const std::string& key);
    void Clear();
    double GetLoadFactor() const;
    std::size_t GetBucketCount() const;
    std::size_t GetEntryCount() const;
    std::string DescribeBuckets() const;
};

// Binary Search Tree (Lecture 13) storing solved session words in alphabetical order.
class WordBST {
private:
    struct TreeNode {
        std::string word;
        TreeNode* left = nullptr;
        TreeNode* right = nullptr;
    };
    TreeNode* root_ = nullptr;
    int size_ = 0;

    static void InorderRec(const TreeNode* node, std::vector<std::string>& outWords);
    static void DestroyRec(TreeNode* node);

public:
    WordBST() = default;
    ~WordBST();
    WordBST(const WordBST&) = delete;
    WordBST& operator=(const WordBST&) = delete;

    void Insert(const std::string& word);
    std::vector<std::string> GetSortedWords() const;
    int Size() const;
    void Clear();
};

// Pure ISO C++ engine encapsulating Hangman state, persistence, and course algorithms.
class GameEngine {
public:
    static const int MAX_UNDOS_PER_ROUND = 2;
    static const int HINT_PENALTY = 25;
    static const int UNDO_PENALTY = 15;
    static const int BASE_LETTER_POINTS = 50;
    static const int STREAK_BONUS_POINTS = 15;
    static const int WRONG_LETTER_PENALTY = 10;

    // One-dimensional configuration arrays indexed by Difficulty (0..2) (Lecture 4).
    static const int DIFFICULTY_MAX_ERRORS[3];
    static const int DIFFICULTY_TIME_LIMIT[3];
    static const double DIFFICULTY_MULTIPLIER[3];

    // Two-dimensional QWERTY keyboard layout array rendered via nested loops (Lecture 5).
    static const int KEYBOARD_ROWS = 3;
    static const int KEYBOARD_COLS = 10;
    static const char KEYBOARD_LAYOUT[KEYBOARD_ROWS][KEYBOARD_COLS];

    GameEngine();
    ~GameEngine();
    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;

    // Initialization & lifecycle methods (Section 10).
    void Initialize(const std::string& baseDir);
    void StartGame(const std::string& playerName);
    GuessOutcome ProcessGuess(char rawLetter);
    bool UseHint(std::string& outHint);
    bool UndoLastMove(std::string& outMessage);
    void UpdateTimerTick();
    void TogglePause();
    void CalculateScore(bool isHit, int revealedCount);
    void CheckGameOver();
    void ResetGame();
    void ReturnToMenu();

    // File operations (Lecture 10).
    void LoadWords();
    void LoadRecords();
    void SaveResult();
    void ClearRecords();
    void LoadSettings();
    void SaveSettings(const GameSettings& newSettings);
    void AppendLog(const std::string& message) const;
    void LoadBinaryStats();
    void SaveBinaryStats() const;
    bool ExportRecordsReport(const std::string& filePath) const;
    long long GetFileSizeBytes(const std::string& relativeOrFullPath) const;

    // Pointer utility demonstrating safe nullptr checking and dereferencing (Lecture 6).
    static void ApplyScoreDelta(int* scorePtr, int delta);

    // Recursive count of hidden '_' characters remaining in masked word (Lecture 11).
    static int CountRemainingLettersRec(const std::string& masked, int length);

    // Sorting algorithms returning the number of pairwise comparisons (Lectures 8 & 9).
    static int BubbleSortRecordsByScoreDesc(std::vector<PlayerRecord>& list);
    static int InsertionSortRecordsByNameAsc(std::vector<PlayerRecord>& list);
    static int SelectionSortRecordsByTimeAsc(std::vector<PlayerRecord>& list);
    static int MergeSortRecordsByAccuracyDesc(std::vector<PlayerRecord>& list);
    static int ShellSortRecordsByScoreDesc(std::vector<PlayerRecord>& list);
    std::vector<PlayerRecord> GetSortedRecords(SortMethod method, int& outComparisons) const;

    // Searching algorithms returning index or -1 if absent (Lecture 7).
    static int LinearSearchRecordsByName(
        const std::vector<PlayerRecord>& list,
        const std::string& query,
        std::vector<int>& outMatchingIndices,
        int& outComparisons);
    static int BinarySearchRecordExact(
        const std::vector<PlayerRecord>& sortedByName,
        const std::string& exactName,
        int& outComparisons);

    // Statistics over loaded records using array iteration (Lecture 4).
    RecordsStats ComputeRecordsStats() const;

    // Graph algorithms over the game's topic mastery network (Lectures 13 & 14).
    std::string RunTopicBFS(int startNode) const;
    std::string RunTopicDFS(int startNode) const;
    std::string RunMasteryDijkstra(int startNode, int targetNode) const;
    std::vector<std::string> GetTopicGraphNodes() const;
    std::string BuildAlgorithmsInspectorReport(int startTopicIdx) const;

    // String & path helpers.
    std::string ResolvePath(const std::string& relativePath) const;
    static std::string ToUpperAscii(const std::string& input);
    static std::string ToLowerAscii(const std::string& input);
    static std::string Trim(const std::string& input);
    static std::string SanitizeCsvField(const std::string& input);
    static std::string DifficultyToString(Difficulty diff);
    static Difficulty StringToDifficulty(const std::string& text);

    // Read-only state accessors.
    GameState GetState() const { return state_; }
    const std::string& GetPlayerName() const { return playerName_; }
    const std::string& GetMaskedWord() const { return maskedWord_; }
    std::string GetSecretWord() const;
    std::string GetCurrentCategory() const;
    std::string GetCurrentHint() const;
    int GetScore() const { return score_; }
    int GetErrors() const { return errors_; }
    int GetMaxErrors() const { return maxErrors_; }
    int GetRemainingTime() const { return remainingTimeSec_; }
    int GetElapsedTime() const { return elapsedTimeSec_; }
    int GetStreak() const { return streak_; }
    int GetRemainingHints() const { return hintQueue_.Size(); }
    int GetRemainingUndos() const { return remainingUndos_; }
    int GetUndoStackSize() const { return moveStack_.Size(); }
    double GetAccuracy() const;
    std::string GetGrade() const;
    bool IsNewBestScore() const { return isNewBestScore_; }
    bool IsTimedOut() const { return timedOut_; }
    int GetLetterStatus(char upperLetter) const;
    std::string GetWrongLettersText() const;
    std::string GetMoveHistoryText() const;
    const std::string& GetLastFeedback() const { return lastFeedback_; }
    const GameSettings& GetSettings() const { return settings_; }
    const std::vector<PlayerRecord>& GetRecords() const { return records_; }
    BinaryStats GetBinaryStats() const { return binaryStats_; }
    int GetWordBankSize() const { return static_cast<int>(wordBank_.size()); }
    int GetWordCountForSettings() const;
    std::vector<std::string> GetCategories() const;

private:
    std::string baseDir_;
    std::vector<WordEntry> wordBank_;
    std::vector<PlayerRecord> records_;
    GameSettings settings_;
    BinaryStats binaryStats_;
    std::unordered_map<std::string, int> categoryWins_;

    // Safe non-owning pointer to the active word inside wordBank_ (Lecture 6).
    const WordEntry* currentWordPtr_ = nullptr;
    int lastWordIndex_ = -1;

    GameState state_ = GameState::MainMenu;
    std::string playerName_ = "Player1";
    std::string maskedWord_;
    std::string lastFeedback_ = "Pick a letter on the keyboard to begin!";
    int score_ = 0;
    int errors_ = 0;
    int maxErrors_ = 6;
    int remainingTimeSec_ = 120;
    int elapsedTimeSec_ = 0;
    int correctGuesses_ = 0;
    int totalGuesses_ = 0;
    int streak_ = 0;
    int hintsUsed_ = 0;
    int remainingUndos_ = MAX_UNDOS_PER_ROUND;
    bool letterUsed_[26]{};
    bool resultSaved_ = false;
    bool isNewBestScore_ = false;
    bool timedOut_ = false;

    MoveStack moveStack_;
    HintQueue hintQueue_;
    LetterHashTable letterTable_;
    WordBST solvedWordsTree_;

    // Head/tail pointers for per-round singly linked list log (Lecture 11).
    LogNode* logHead_ = nullptr;
    LogNode* logTail_ = nullptr;

    // Topic progression graph (Lectures 13 & 14).
    std::vector<std::string> topicNodes_;
    std::vector<std::vector<int>> topicAdjList_;
    std::vector<std::vector<WeightedEdge>> topicWeightedGraph_;

    void SeedDefaultWords();
    void WriteDefaultWordsFile(const std::string& path) const;
    void PopulateHintQueue();
    void AppendMoveLog(const std::string& text);
    void ClearMoveLog();
    static void FormatMoveLogRec(const LogNode* node, int index, std::string& outText);
    void RebuildCategoryWinsMap();
    void BuildTopicGraph();
    static void DfsRec(const std::vector<std::vector<int>>& graph, int vertex, std::vector<bool>& visited, std::vector<int>& order);
    static void MergeByAccuracy(std::vector<PlayerRecord>& list, int left, int mid, int right, int& comparisons);
    static void MergeSortRec(std::vector<PlayerRecord>& list, int left, int right, int& comparisons);
    int PickRandomWordIndex();
};

} // namespace HangmanCore
