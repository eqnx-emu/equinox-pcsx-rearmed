#pragma once

enum class MenuItem { Continue, SaveState, LoadState, Speed, Restart, Video, Disc, Exit };
enum class MenuAction { None, Close, SaveState, LoadState, ChangeSlot, ChangeSpeed, Restart, OpenVideo, NextDisc, Exit };

// In-game menu state. Left and right change the slot of the two state items, and the speed.
// The disc item ("Disc 1 of 2") is shown only for a game with more than one disc.
class Menu {
public:
    bool isOpen() const { return open_; }
    void open();
    void close() { open_ = false; }
    // Of the current slot, 1 to kStateSlots.
    void setHasState(bool has) { hasState_ = has; }
    bool hasState() const { return hasState_; }
    void setSlot(int slot) { slot_ = slot; }
    int speed() const { return speed_; }  // 1 to kMaxSpeed
    int slot() const { return slot_; }
    // The selected item loses something: it acts on the second press.
    void ask() { asking_ = true; }
    bool asking() const { return asking_; }
    // current is 0-based; a count of 0 or 1 hides the disc item.
    void setDiscs(unsigned count, unsigned current);
    unsigned discCount() const { return discCount_; }
    unsigned disc() const { return disc_; }
    bool shown(MenuItem i) const { return i != MenuItem::Disc || discCount_ > 1; }
    MenuItem selected() const { return sel_; }

    MenuAction up();
    MenuAction down();
    MenuAction change(int dir);  // left -1, right 1
    MenuAction confirm();
    MenuAction back();  // same as Close

private:
    void move(int dir);
    bool open_ = false;
    bool hasState_ = false;
    bool asking_ = false;
    int slot_ = 1;
    int speed_ = 1;
    unsigned discCount_ = 0, disc_ = 0;
    MenuItem sel_ = MenuItem::Continue;
};
