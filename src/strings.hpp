#pragma once

enum class Lang { PtBR, EnUS };
enum class Str {
    Continue, SaveState, LoadState, Exit, StateSaved, StateLoaded,
    SaveFailed, NoState, OpenFromEquinox, RomNotFound, RomUnreadable,
    MissingTrack, RomUnsupported, BackToEquinox, DiscOf,
    Video, VideoTitle, Size, Smoothing, Filter, Border, UseDefault, Back,
    SizeOriginal, Size87, Size43, SizeFull, SmoothPixel, SmoothSharp, SmoothSoft,
    FilterNone, FilterScanlines, FilterNtsc, BorderEquinox, BorderCover, BorderTv,
    BorderBlack, VideoSaveFailed, DiscChanged, DiscSwapFailed,
    FilterZfastCrt, FilterCrtEasymode, FilterCrtLottes, FilterCrtHyllian, FilterCrtGeom,
    Intensity, IntensityLight, IntensityMedium, IntensityStrong,
    HintChoose, HintBackToGame, HintChange, SlotOf, SlotEmpty, Speed, Restart, RestartSure, ExitUnsaved, Resumed, SmoothOffWithFilter, VideoHint,
    DescNone, DescScanlines, DescNtsc, DescZfastCrt, DescCrtEasymode, DescCrtLottes, DescCrtHyllian,
    DescCrtGeom
};

// UTF-8 text, never null. DiscOf is a format with two %u: the disc and the count.
const char* tr(Lang lang, Str s);
