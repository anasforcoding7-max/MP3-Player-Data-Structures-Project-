"""Run with python gui.py after installing PySide6-Essentials.
Rebuild the helper if the C++ code changes:
g++ -std=c++11 -O2 -static -s -DPLAYER_GUI gui/qt_backend.cpp *.cpp -o gui/qt_backend.exe
"""
import re
import subprocess
from pathlib import Path
from PySide6.QtCore import QTimer
from PySide6.QtWidgets import (QApplication, QWidget, QLabel, QPushButton, QComboBox,
    QTreeWidget, QTreeWidgetItem, QVBoxLayout, QGridLayout, QHBoxLayout, QHeaderView, QInputDialog,
    QMessageBox, QCheckBox, QDialog, QDialogButtonBox, QLineEdit)

ROOT = Path(__file__).resolve().parent

def button(text, action, primary=False):
    return QPushButton(text, clicked=action, objectName="primary" if primary else "")

def row(*widgets):
    layout = QHBoxLayout()
    layout.setSpacing(10)
    for widget in widgets:
        layout.addWidget(widget)
    return layout

def table():
    view = QTreeWidget(rootIsDecorated=False, uniformRowHeights=True)
    view.setHeaderLabels(["Song", "Artist", "Plays"])
    view.header().setStretchLastSection(False)
    view.header().setSectionResizeMode(QHeaderView.Stretch)
    view.header().setSectionResizeMode(2, QHeaderView.ResizeToContents)
    return view

class Player(QWidget):
    def __init__(self, user):
        super().__init__(windowTitle="MP3 Player")
        self.resize(980, 690)
        self.engine = subprocess.Popen([ROOT / "gui/qt_backend.exe"], cwd=ROOT,
            stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8",
            errors="replace", creationflags=subprocess.CREATE_NO_WINDOW)
        self.engine.stdin.write(user + "\n")
        self.query = ""
        self.search = QComboBox(editable=True, insertPolicy=QComboBox.NoInsert)
        self.search.lineEdit().setPlaceholderText("Song or artist")
        # Combine duplicate Return signals from the editable dropdown.
        submit = QTimer(self, singleShot=True, timeout=self.find)
        self.search.lineEdit().returnPressed.connect(submit.start)
        self.sort = QComboBox(activated=self.show_library)
        self.sort.addItems(["Library order", "Most played", "Least played", "Recently played", "Top five"])
        self.lists = QComboBox(activated=self.show_tracks)
        self.order = QComboBox(activated=self.show_tracks)
        self.order.addItems(["Saved order", "Shuffle · Preorder", "Shuffle · Inorder", "Shuffle · Postorder"])
        self.library, self.tracks = table(), table()
        self.count = QLabel()
        self.playing = QLabel("No song played yet")
        self.status = QLabel(objectName="status")

        grid = QGridLayout(self)
        grid.setContentsMargins(24, 18, 24, 18)
        grid.setSpacing(10)
        grid.addWidget(QLabel("♫   MP3 Player", objectName="title"), 0, 0)
        grid.addWidget(QLabel("Profile   /   " + user), 0, 1)
        grid.addLayout(row(QLabel("Shared library"), self.sort), 1, 0)
        grid.addLayout(row(self.count, button("+   New playlist", self.create)), 1, 1)
        tools = row(self.search, button("Search", self.find, True), button("Reset", self.reset))
        tools.setStretch(0, 1)
        grid.addLayout(tools, 2, 0)
        grid.addLayout(row(self.lists, self.order), 2, 1)
        grid.addWidget(self.library, 3, 0)
        grid.addWidget(self.tracks, 3, 1)
        grid.addLayout(self.controls(self.library, "+   Add to playlist", "add"), 4, 0)
        grid.addLayout(self.controls(self.tracks, "Remove song", "remove"), 4, 1)
        grid.addWidget(self.playing, 5, 0)
        grid.addWidget(self.status, 5, 1)
        self.load_lists()
        self.show_library()

    def controls(self, view, label, action):
        def play():
            self.action("play", view)
        view.itemDoubleClicked.connect(play)
        return row(button("▶   Play", play, True), button(label, lambda: self.action(action, view)))

    # Send one line to the C++ player. A blank line ends its reply.
    def request(self, action, value=0, text=""):
        print(action, self.lists.currentIndex(), value, text, file=self.engine.stdin, flush=True)
        rows = []
        for line in self.engine.stdout:
            if line == "\n":
                return rows
            tag, _, data = line.rstrip("\n").partition("|")
            if tag in ("song", "list", "query"):
                rows.append(data)
            else:
                self.status.setText(line.strip())
        raise RuntimeError(self.status.text())

    def load_lists(self, index=0):
        self.lists.clear()
        self.lists.addItems(self.request("lists"))
        self.lists.setCurrentIndex(index)
        self.show_tracks()

    def fill(self, view, rows):
        old = view.currentItem()
        selected = old.song_id if old else None
        view.clear()
        for line in rows:
            song_id, title, artist, plays = line.split("|")
            item = QTreeWidgetItem(view, [title, artist, plays])
            item.song_id = song_id
            if song_id == selected or not view.currentItem():
                view.setCurrentItem(item)

    def show_tracks(self):
        rows = self.request("tracks", self.order.currentIndex())
        self.fill(self.tracks, rows)
        self.count.setText(f"Playlists   ·   {len(rows)} tracks")

    def show_library(self):
        rows = self.request("library", self.sort.currentIndex(), self.query)
        self.fill(self.library, rows)
        self.status.setText("No matching songs" if not rows else f"{len(rows)} songs shown")

    def find(self):
        self.query = self.search.currentText()
        if self.query:
            self.search.clear()
            self.search.addItems(self.request("search", text=self.query))
            self.search.setEditText(self.query)
        self.sort.setCurrentIndex(0)
        self.show_library()

    def reset(self):
        self.search.clearEditText()
        self.find()

    def create(self):
        dialog = QDialog(self, windowTitle="New playlist")
        name = QLineEdit(placeholderText="Playlist name")
        all_songs = QCheckBox("Add all songs")
        buttons = QDialogButtonBox(QDialogButtonBox.Ok | QDialogButtonBox.Cancel,
                                   accepted=dialog.accept, rejected=dialog.reject)
        layout = QVBoxLayout(dialog)
        for widget in (name, all_songs, buttons):
            layout.addWidget(widget)
        if dialog.exec() and name.text():
            self.request("create", int(all_songs.isChecked()), name.text())
            self.order.setCurrentIndex(0)
            self.load_lists(self.lists.count())

    def action(self, action, view):
        song = view.currentItem()
        if not song:
            return self.status.setText("Select a song first")
        if action == "add" and self.lists.currentIndex() < 0:
            return self.status.setText("Create a playlist first")
        self.status.clear()
        self.request(action, song.song_id)
        if action == "play":
            self.playing.setText("▶   " + song.text(0) + "  ·  " + song.text(1))
            self.show_library()
        self.show_tracks()

    def closeEvent(self, event):
        self.engine.stdin.close()
        self.engine.wait()

if __name__ == "__main__":
    app = QApplication([])
    app.setStyle("Fusion")
    app.setStyleSheet((ROOT / "gui/player.qss").read_text())
    user, ok = QInputDialog.getText(None, "MP3 Player", "Username (use default for original playlists)")
    while ok and not re.fullmatch(r"[a-zA-Z0-9_]+", user):
        user, ok = QInputDialog.getText(None, "MP3 Player", "Use letters, numbers or underscores")
    if ok:
        try:
            window = Player(user)
            window.show()
            app.exec()
        except (OSError, RuntimeError) as error:
            QMessageBox.warning(None, "MP3 Player", str(error))
