#include "menu.hpp"

#include "paths.hpp"

namespace {
constexpr int kCount = 7;
}

void Menu::open() {
    open_ = true;
    asking_ = false;
    sel_ = MenuItem::Continue;
}

void Menu::setDiscs(unsigned count, unsigned current) {
    discCount_ = count;
    disc_ = current < count ? current : 0;
    if (!shown(sel_)) sel_ = MenuItem::Continue;
}

void Menu::move(int dir) {
    int i = static_cast<int>(sel_);
    do {
        i = (i + dir + kCount) % kCount;
    } while (!shown(static_cast<MenuItem>(i)));
    sel_ = static_cast<MenuItem>(i);
    asking_ = false;
}

MenuAction Menu::up() {
    if (open_) move(-1);
    return MenuAction::None;
}

MenuAction Menu::down() {
    if (open_) move(1);
    return MenuAction::None;
}

MenuAction Menu::change(int dir) {
    if (!open_ || (sel_ != MenuItem::SaveState && sel_ != MenuItem::LoadState)) return MenuAction::None;
    slot_ = (slot_ - 1 + dir + kStateSlots) % kStateSlots + 1;
    return MenuAction::ChangeSlot;
}

MenuAction Menu::confirm() {
    if (!open_) return MenuAction::None;
    switch (sel_) {
        case MenuItem::Continue: open_ = false; return MenuAction::Close;
        case MenuItem::SaveState: return MenuAction::SaveState;
        case MenuItem::LoadState: return hasState_ ? MenuAction::LoadState : MenuAction::None;
        case MenuItem::Restart:
            if (asking_) return MenuAction::Restart;
            asking_ = true;
            return MenuAction::None;
        case MenuItem::Video: return MenuAction::OpenVideo;
        case MenuItem::Disc: return discCount_ > 1 ? MenuAction::NextDisc : MenuAction::None;
        case MenuItem::Exit: return MenuAction::Exit;
    }
    return MenuAction::None;
}

MenuAction Menu::back() {
    if (!open_) return MenuAction::None;
    open_ = false;
    return MenuAction::Close;
}
