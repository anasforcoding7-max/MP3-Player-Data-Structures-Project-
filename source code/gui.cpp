#include "player.h"
#include "binary_tree.h"
#include <QtWidgets>

class PlayerWindow : public QWidget {
    Player player;
    QGridLayout grid{this};
    QLineEdit search;
    QComboBox sort, playlists, shuffle;
    QListWidget library, tracks;
    QLabel total, status, last{"No songs played yet"};
    Playlist* current = nullptr;
    int results[MAX_SONGS], songs[MAX_SONGS], positions[MAX_SONGS];

    QString title(int index) {
        const Song& song = player.library[index];
        return QString::fromStdString(song.title + " - " + song.artist);
    }

    void showLibrary() {
        library.clear();
        int count = 0;
        int order = sort.currentIndex();
        for (int i = 0; i < player.songCount; i++) {
            const Song& song = player.library[i];
            if (!title(i).contains(search.text(), Qt::CaseInsensitive)) continue;
            if (order == 3 && !song.lastPlay) continue;
            if (order == 4 && !song.plays) continue;
            // Each visible row keeps its original library index after sorting.
            results[count++] = i;
        }
        player.sortResults(results, count, order == 4 ? 1 : order);
        if (order == 4 && count > 5) count = 5;
        for (int i = 0; i < count; i++) {
            int index = results[i];
            library.addItem(title(index) + QString("  (%1 plays)").arg(player.library[index].plays));
        }
        if (!count) library.addItem("No matching songs");
        if (!count) library.item(0)->setFlags(Qt::NoItemFlags);
    }

    void showPlaylist() {
        status.clear();
        tracks.clear();
        current = player.firstPlaylist;
        for (int i = 0; i < playlists.currentIndex(); i++) current = current->next;
        BinaryTree<int> tree;
        int count = 0;
        SongNode* first = current ? current->songs.first() : nullptr;
        for (SongNode* node = first; node; node = node->next) {
            songs[count] = node->songIndex;
            positions[count] = count;
            tree.add(count++);
        }
        tree.traverse(shuffle.currentIndex(), positions);
        for (int i = 0; i < count; i++) tracks.addItem(title(songs[positions[i]]));
        total.setText(QString("%1 songs").arg(count));
        if (current && count == 0) total.setText("0 songs - Playlist is empty.");
    }

    void createPlaylist() {
        QString name = QInputDialog::getText(this, "New playlist", "Name");
        if (name.isEmpty()) return;
        Playlist* list = player.appendPlaylist(name.toStdString());
        if (QMessageBox::question(this, name, "Add all songs?") == QMessageBox::Yes)
            for (int i = 0; i < player.songCount; i++) list->songs.append(i);
        player.savePlaylists();
        playlists.addItem(name);
        playlists.setCurrentIndex(playlists.count() - 1);
    }

    void editPlaylist(bool add) {
        if (!current) return message("Create a playlist first.");
        int count = current->songs.size();
        if (add) {
            if (library.selectedItems().isEmpty()) return message("Select a song first.");
            bool ok;
            int position = QInputDialog::getInt(this, "Add song", "Position in saved playlist:",
                                                count + 1, 1, count + 1, 1, &ok);
            if (!ok) return;
            if (!current->songs.insert(results[library.currentRow()], position))
                return message("Already in this playlist.");
            shuffle.setCurrentIndex(0);
        } else {
            if (count == 0) return message("Playlist is empty.");
            if (tracks.selectedItems().isEmpty()) return message("Select a song first.");
            // Shuffled rows start at zero. The linked list uses saved positions starting at one.
            int position = positions[tracks.currentRow()] + 1;
            if (!current->songs.remove(position)) return message("Song doesn't exist");
        }
        player.savePlaylists();
        showPlaylist();
        status.setText(add ? "Song successfully added" : "Song deleted successfully");
    }

    void play(bool fromLibrary) {
        QListWidget& list = fromLibrary ? library : tracks;
        if (list.selectedItems().isEmpty()) return message("Select a song first.");
        int row = list.currentRow();
        int index = fromLibrary ? results[row] : songs[positions[row]];
        player.recordPlay(index);
        last.setText("Last played: " + title(index));
        showLibrary();
    }

    void message(QString text) {
        QMessageBox::information(this, "Music Player", text);
    }

    void findSongs() {
        if (!search.text().isEmpty()) player.history.push(search.text().toStdString());
        sort.setCurrentIndex(0);
        showLibrary();
    }

    void showHistory() {
        Stack<std::string> copy = player.history;
        std::string query;
        QStringList history;
        while (copy.pop(query)) history.append(QString::fromStdString(query));
        message(history.isEmpty() ? "No searches yet." : history.join("\n"));
    }

    template <class Action>
    void button(QString text, int row, int column, Action action) {
        QPushButton* b = new QPushButton(text);
        grid.addWidget(b, row, column);
        connect(b, &QPushButton::clicked, this, action);
    }

    void setupLayout() {
        resize(880, 480);
        search.setPlaceholderText("Song or artist");
        search.setClearButtonEnabled(true);
        sort.addItems({"Title A-Z", "Most played", "Least played", "Recently played", "Top five"});
        shuffle.addItems({"Playlist order", "Pre-order", "In-order", "Post-order"});
        for (Playlist* p = player.firstPlaylist; p; p = p->next)
            playlists.addItem(QString::fromStdString(p->name));

        grid.addWidget(&search, 0, 0);
        grid.addWidget(&sort, 1, 0);
        grid.addWidget(&playlists, 0, 2);
        grid.addWidget(&shuffle, 1, 2);
        grid.addWidget(&total, 1, 3);
        grid.addWidget(&library, 2, 0, 1, 2);
        grid.addWidget(&tracks, 2, 2, 1, 2);
        grid.addWidget(&last, 4, 0, 1, 2);
        grid.addWidget(&status, 4, 2, 1, 2);

        button("Search", 0, 1, &PlayerWindow::findSongs);
        button("History", 1, 1, &PlayerWindow::showHistory);
        button("New playlist", 0, 3, &PlayerWindow::createPlaylist);
        button("Play from library", 3, 0, [this] { play(true); });
        button("Add", 3, 1, [this] { editPlaylist(true); });
        button("Play from playlist", 3, 2, [this] { play(false); });
        button("Remove", 3, 3, [this] { editPlaylist(false); });

        connect(&search, &QLineEdit::returnPressed, this, &PlayerWindow::findSongs);
        connect(&search, &QLineEdit::textChanged, this, &PlayerWindow::showLibrary);
        connect(&sort, &QComboBox::currentIndexChanged, this, &PlayerWindow::showLibrary);
        connect(&playlists, &QComboBox::currentIndexChanged, this, &PlayerWindow::showPlaylist);
        connect(&shuffle, &QComboBox::currentIndexChanged, this, &PlayerWindow::showPlaylist);
    }

public:
    void start() {
        QString user = QInputDialog::getText(this, "Music Player", "Username");
        if (user.isNull()) return;
        if (!validUsername(user.toStdString())) return message("Use letters, numbers or underscores.");
        if (!player.loadProfile(user.toStdString())) return message("Could not load the profile.");

        setWindowTitle("Music Player - " + user);
        setupLayout();
        showLibrary();
        showPlaylist();
        show();
    }
};

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    QDir folder(app.applicationDirPath());
    if (folder.dirName() == "gui") folder.cdUp();
    QDir::setCurrent(folder.absolutePath());
    PlayerWindow window;
    window.start();
    return window.isVisible() ? app.exec() : 0;
}
