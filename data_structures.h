#pragma once

#include <string>

constexpr int MAX_SONGS = 30;
constexpr int MAX_LISTS = 20;
constexpr int MAX_HISTORY = 100;

struct Song {
    int id;
    int plays;
    std::string title;
    std::string artist;
};

class SongList {
    struct Node {
        int id;
        Node *next, *prev;
        explicit Node(int value) : id(value), next(nullptr), prev(nullptr) {}
    };
    Node *first = nullptr, *last = nullptr;

public:
    ~SongList();
    SongList() = default;
    SongList(const SongList&) = delete;
    SongList& operator=(const SongList&) = delete;
    void add(int id);
    int get(int position) const;
    void clear();
    void moveFrom(SongList& other);
    bool remove(int position);
};

template <class T>
class Stack {
    T items[MAX_HISTORY];
    int count = 0;

public:
    void push(const T& item) { if (count < MAX_HISTORY) items[count++] = item; }
    int size() const { return count; }
    T recent(int n) const { return items[count - n - 1]; }
};

template <class T>
class Tree {
    struct Node {
        T value;
        Node *left, *right;
        explicit Node(T v) : value(v), left(nullptr), right(nullptr) {}
    };
    Node *root = nullptr;
    void add(Node *&node, T value);
    void print(Node *node, int order) const;
    void clear(Node *node);

public:
    ~Tree();
    void add(T value);
    void display(int order) const;
};

struct Playlist {
    std::string name;
    SongList songs;
};
