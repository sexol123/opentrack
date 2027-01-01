#ifdef __linux__

#include "evdev-shortcuts.hpp"
#include "qxtglobalshortcut_p.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#include <QTextStream>

#include <xkbcommon/xkbcommon.h>
#include <xkbcommon/xkbcommon-keysyms.h>

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <unistd.h>

namespace {

constexpr int nbits_for(int bits)
{
    return (bits + (8 * sizeof(unsigned long)) - 1) / (8 * sizeof(unsigned long));
}

bool test_bit(const unsigned long* arr, int bit)
{
    return (arr[bit / (8 * sizeof(unsigned long))] >> (bit % (8 * sizeof(unsigned long)))) & 1UL;
}

bool is_keyboard_device(int fd)
{
    unsigned long ev_bits[nbits_for(EV_MAX + 1)] {};
    if (ioctl(fd, EVIOCGBIT(0, sizeof(ev_bits)), ev_bits) < 0)
        return false;
    if (!test_bit(ev_bits, EV_KEY))
        return false;

    unsigned long key_bits[nbits_for(KEY_MAX + 1)] {};
    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(key_bits)), key_bits) < 0)
        return false;

    return test_bit(key_bits, KEY_A) || test_bit(key_bits, KEY_SPACE) || test_bit(key_bits, KEY_ENTER);
}

Qt::KeyboardModifier evdev_mod_bit(quint16 code)
{
    switch (code)
    {
    case KEY_LEFTSHIFT:
    case KEY_RIGHTSHIFT:
        return Qt::ShiftModifier;
    case KEY_LEFTCTRL:
    case KEY_RIGHTCTRL:
        return Qt::ControlModifier;
    case KEY_LEFTALT:
    case KEY_RIGHTALT:
        return Qt::AltModifier;
    case KEY_LEFTMETA:
    case KEY_RIGHTMETA:
        return Qt::MetaModifier;
    default:
        return Qt::NoModifier;
    }
}

struct KeyPair
{
    Qt::Key key = Qt::Key(0);
    bool keypad = false;
};

KeyPair evdev_code_to_qt(quint16 code)
{
    switch (code)
    {
    // Letters (QWERTY layout order in linux/input-event-codes.h)
    case KEY_Q: return { Qt::Key_Q };
    case KEY_W: return { Qt::Key_W };
    case KEY_E: return { Qt::Key_E };
    case KEY_R: return { Qt::Key_R };
    case KEY_T: return { Qt::Key_T };
    case KEY_Y: return { Qt::Key_Y };
    case KEY_U: return { Qt::Key_U };
    case KEY_I: return { Qt::Key_I };
    case KEY_O: return { Qt::Key_O };
    case KEY_P: return { Qt::Key_P };
    case KEY_A: return { Qt::Key_A };
    case KEY_S: return { Qt::Key_S };
    case KEY_D: return { Qt::Key_D };
    case KEY_F: return { Qt::Key_F };
    case KEY_G: return { Qt::Key_G };
    case KEY_H: return { Qt::Key_H };
    case KEY_J: return { Qt::Key_J };
    case KEY_K: return { Qt::Key_K };
    case KEY_L: return { Qt::Key_L };
    case KEY_Z: return { Qt::Key_Z };
    case KEY_X: return { Qt::Key_X };
    case KEY_C: return { Qt::Key_C };
    case KEY_V: return { Qt::Key_V };
    case KEY_B: return { Qt::Key_B };
    case KEY_N: return { Qt::Key_N };
    case KEY_M: return { Qt::Key_M };

    // Digits
    case KEY_1: return { Qt::Key_1 };
    case KEY_2: return { Qt::Key_2 };
    case KEY_3: return { Qt::Key_3 };
    case KEY_4: return { Qt::Key_4 };
    case KEY_5: return { Qt::Key_5 };
    case KEY_6: return { Qt::Key_6 };
    case KEY_7: return { Qt::Key_7 };
    case KEY_8: return { Qt::Key_8 };
    case KEY_9: return { Qt::Key_9 };
    case KEY_0: return { Qt::Key_0 };

    // Punctuation & symbols
    case KEY_MINUS:      return { Qt::Key_Minus };
    case KEY_EQUAL:      return { Qt::Key_Equal };
    case KEY_LEFTBRACE:  return { Qt::Key_BracketLeft };
    case KEY_RIGHTBRACE: return { Qt::Key_BracketRight };
    case KEY_SEMICOLON:  return { Qt::Key_Semicolon };
    case KEY_APOSTROPHE: return { Qt::Key_Apostrophe };
    case KEY_GRAVE:      return { Qt::Key_QuoteLeft };
    case KEY_BACKSLASH:  return { Qt::Key_Backslash };
    case KEY_COMMA:      return { Qt::Key_Comma };
    case KEY_DOT:        return { Qt::Key_Period };
    case KEY_SLASH:      return { Qt::Key_Slash };
    case KEY_SPACE:      return { Qt::Key_Space };

    // Function keys
    case KEY_F1:  return { Qt::Key_F1 };
    case KEY_F2:  return { Qt::Key_F2 };
    case KEY_F3:  return { Qt::Key_F3 };
    case KEY_F4:  return { Qt::Key_F4 };
    case KEY_F5:  return { Qt::Key_F5 };
    case KEY_F6:  return { Qt::Key_F6 };
    case KEY_F7:  return { Qt::Key_F7 };
    case KEY_F8:  return { Qt::Key_F8 };
    case KEY_F9:  return { Qt::Key_F9 };
    case KEY_F10: return { Qt::Key_F10 };
    case KEY_F11: return { Qt::Key_F11 };
    case KEY_F12: return { Qt::Key_F12 };
    case KEY_F13: return { Qt::Key_F13 };
    case KEY_F14: return { Qt::Key_F14 };
    case KEY_F15: return { Qt::Key_F15 };
    case KEY_F16: return { Qt::Key_F16 };
    case KEY_F17: return { Qt::Key_F17 };
    case KEY_F18: return { Qt::Key_F18 };
    case KEY_F19: return { Qt::Key_F19 };
    case KEY_F20: return { Qt::Key_F20 };
    case KEY_F21: return { Qt::Key_F21 };
    case KEY_F22: return { Qt::Key_F22 };
    case KEY_F23: return { Qt::Key_F23 };
    case KEY_F24: return { Qt::Key_F24 };

    // Control & navigation
    case KEY_ESC:        return { Qt::Key_Escape };
    case KEY_TAB:        return { Qt::Key_Tab };
    case KEY_BACKSPACE:  return { Qt::Key_Backspace };
    case KEY_ENTER:      return { Qt::Key_Return };
    case KEY_INSERT:     return { Qt::Key_Insert };
    case KEY_DELETE:     return { Qt::Key_Delete };
    case KEY_HOME:       return { Qt::Key_Home };
    case KEY_END:        return { Qt::Key_End };
    case KEY_PAGEUP:     return { Qt::Key_PageUp };
    case KEY_PAGEDOWN:   return { Qt::Key_PageDown };
    case KEY_UP:         return { Qt::Key_Up };
    case KEY_DOWN:       return { Qt::Key_Down };
    case KEY_LEFT:       return { Qt::Key_Left };
    case KEY_RIGHT:      return { Qt::Key_Right };
    case KEY_PAUSE:      return { Qt::Key_Pause };
    case KEY_SCROLLLOCK: return { Qt::Key_ScrollLock };
    case KEY_SYSRQ:      return { Qt::Key_Print };
    case KEY_CAPSLOCK:   return { Qt::Key_CapsLock };
    case KEY_NUMLOCK:    return { Qt::Key_NumLock };

    // Keypad
    case KEY_KP0:        return { Qt::Key_0, true };
    case KEY_KP1:        return { Qt::Key_1, true };
    case KEY_KP2:        return { Qt::Key_2, true };
    case KEY_KP3:        return { Qt::Key_3, true };
    case KEY_KP4:        return { Qt::Key_4, true };
    case KEY_KP5:        return { Qt::Key_5, true };
    case KEY_KP6:        return { Qt::Key_6, true };
    case KEY_KP7:        return { Qt::Key_7, true };
    case KEY_KP8:        return { Qt::Key_8, true };
    case KEY_KP9:        return { Qt::Key_9, true };
    case KEY_KPDOT:      return { Qt::Key_Period, true };
    case KEY_KPPLUS:     return { Qt::Key_Plus, true };
    case KEY_KPMINUS:    return { Qt::Key_Minus, true };
    case KEY_KPASTERISK: return { Qt::Key_Asterisk, true };
    case KEY_KPSLASH:    return { Qt::Key_Slash, true };
    case KEY_KPENTER:    return { Qt::Key_Enter, true };

    default:
        return {};
    }
}

Qt::Key xkb_sym_to_qt(xkb_keysym_t sym)
{
    if (sym >= XKB_KEY_a && sym <= XKB_KEY_z)
        return Qt::Key(Qt::Key_A + (sym - XKB_KEY_a));
    if (sym >= XKB_KEY_A && sym <= XKB_KEY_Z)
        return Qt::Key(Qt::Key_A + (sym - XKB_KEY_A));
    if (sym >= 0x20 && sym <= 0x7e)
        return Qt::Key(sym);
    if (sym >= 0xa0 && sym <= 0xff)
        return Qt::Key(sym);
    if (sym >= XKB_KEY_F1 && sym <= XKB_KEY_F24)
        return Qt::Key(Qt::Key_F1 + (sym - XKB_KEY_F1));

    switch (sym)
    {
    case XKB_KEY_Escape:    return Qt::Key_Escape;
    case XKB_KEY_Tab:       return Qt::Key_Tab;
    case XKB_KEY_BackSpace: return Qt::Key_Backspace;
    case XKB_KEY_Return:    return Qt::Key_Return;
    case XKB_KEY_KP_Enter:  return Qt::Key_Enter;
    case XKB_KEY_Insert:    return Qt::Key_Insert;
    case XKB_KEY_Delete:    return Qt::Key_Delete;
    case XKB_KEY_Home:      return Qt::Key_Home;
    case XKB_KEY_End:       return Qt::Key_End;
    case XKB_KEY_Page_Up:   return Qt::Key_PageUp;
    case XKB_KEY_Page_Down: return Qt::Key_PageDown;
    case XKB_KEY_Left:      return Qt::Key_Left;
    case XKB_KEY_Up:        return Qt::Key_Up;
    case XKB_KEY_Right:     return Qt::Key_Right;
    case XKB_KEY_Down:      return Qt::Key_Down;
    case XKB_KEY_Pause:     return Qt::Key_Pause;
    case XKB_KEY_Scroll_Lock: return Qt::Key_ScrollLock;
    case XKB_KEY_Print:     return Qt::Key_Print;
    case XKB_KEY_Caps_Lock: return Qt::Key_CapsLock;
    case XKB_KEY_Num_Lock:  return Qt::Key_NumLock;
    case XKB_KEY_KP_0:      return Qt::Key_0;
    case XKB_KEY_KP_1:      return Qt::Key_1;
    case XKB_KEY_KP_2:      return Qt::Key_2;
    case XKB_KEY_KP_3:      return Qt::Key_3;
    case XKB_KEY_KP_4:      return Qt::Key_4;
    case XKB_KEY_KP_5:      return Qt::Key_5;
    case XKB_KEY_KP_6:      return Qt::Key_6;
    case XKB_KEY_KP_7:      return Qt::Key_7;
    case XKB_KEY_KP_8:      return Qt::Key_8;
    case XKB_KEY_KP_9:      return Qt::Key_9;
    case XKB_KEY_KP_Decimal:  return Qt::Key_Period;
    case XKB_KEY_KP_Add:      return Qt::Key_Plus;
    case XKB_KEY_KP_Subtract: return Qt::Key_Minus;
    case XKB_KEY_KP_Multiply: return Qt::Key_Asterisk;
    case XKB_KEY_KP_Divide:   return Qt::Key_Slash;
    case XKB_KEY_dead_circumflex: return Qt::Key_AsciiCircum;
    case XKB_KEY_dead_grave:      return Qt::Key_QuoteLeft;
    case XKB_KEY_dead_acute:      return Qt::Key_acute;
    case XKB_KEY_dead_tilde:      return Qt::Key_AsciiTilde;
    case XKB_KEY_dead_diaeresis:  return Qt::Key_diaeresis;
    default:
        return Qt::Key(0);
    }
}

} // namespace

EvdevShortcutManager& EvdevShortcutManager::instance()
{
    static EvdevShortcutManager mgr;
    return mgr;
}

EvdevShortcutManager::EvdevShortcutManager(QObject* parent) : QObject(parent)
{
    connect(&dir_watcher_, &QFileSystemWatcher::directoryChanged,
            this, [this] { scan_devices(); });
}

EvdevShortcutManager::~EvdevShortcutManager()
{
    for (const auto& dev : devices_)
    {
        if (dev && dev->fd >= 0)
            ::close(dev->fd);
    }
    devices_.clear();

    if (xkb_keymap_)
        xkb_keymap_unref(xkb_keymap_);
    if (xkb_ctx_)
        xkb_context_unref(xkb_ctx_);
}

void EvdevShortcutManager::init_xkb()
{
    if (xkb_keymap_)
        return;

    xkb_ctx_ = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    if (!xkb_ctx_)
        return;

    QByteArray layout_bytes, variant_bytes, model_bytes;
    xkb_rule_names names {};
    names.rules = "evdev";

    const QString kxkbrc = QStandardPaths::locate(QStandardPaths::ConfigLocation, QStringLiteral("kxkbrc"));
    if (!kxkbrc.isEmpty())
    {
        QSettings cfg(kxkbrc, QSettings::IniFormat);
        cfg.beginGroup(QStringLiteral("Layout"));
        const QString layouts = cfg.value(QStringLiteral("LayoutList")).toString();
        const QString variants = cfg.value(QStringLiteral("VariantList")).toString();
        const QString model = cfg.value(QStringLiteral("Model")).toString();
        if (!layouts.isEmpty())
        {
            layout_bytes = layouts.toUtf8();
            names.layout = layout_bytes.constData();
        }
        if (!variants.isEmpty())
        {
            variant_bytes = variants.toUtf8();
            names.variant = variant_bytes.constData();
        }
        if (!model.isEmpty())
        {
            model_bytes = model.toUtf8();
            names.model = model_bytes.constData();
        }
    }
    else if (qEnvironmentVariableIsEmpty("XKB_DEFAULT_LAYOUT"))
    {
        QFile kbd(QStringLiteral("/etc/default/keyboard"));
        if (kbd.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            QTextStream in(&kbd);
            while (!in.atEnd())
            {
                const QString line = in.readLine().trimmed();
                if (line.startsWith(QLatin1String("XKBLAYOUT=")))
                {
                    layout_bytes = line.mid(10).remove(QLatin1Char('"')).toUtf8();
                    if (!layout_bytes.isEmpty())
                        names.layout = layout_bytes.constData();
                }
                else if (line.startsWith(QLatin1String("XKBVARIANT=")))
                {
                    variant_bytes = line.mid(11).remove(QLatin1Char('"')).toUtf8();
                    if (!variant_bytes.isEmpty())
                        names.variant = variant_bytes.constData();
                }
                else if (line.startsWith(QLatin1String("XKBMODEL=")))
                {
                    model_bytes = line.mid(9).remove(QLatin1Char('"')).toUtf8();
                    if (!model_bytes.isEmpty())
                        names.model = model_bytes.constData();
                }
            }
        }
    }

    xkb_keymap_ = xkb_keymap_new_from_names(xkb_ctx_,
                                            names.layout ? &names : nullptr,
                                            XKB_KEYMAP_COMPILE_NO_FLAGS);
    if (!xkb_keymap_)
        xkb_keymap_ = xkb_keymap_new_from_names(xkb_ctx_, nullptr, XKB_KEYMAP_COMPILE_NO_FLAGS);
}

Qt::Key EvdevShortcutManager::translate_key(quint16 evdev_code, bool& is_keypad) const
{
    const KeyPair fallback = evdev_code_to_qt(evdev_code);
    is_keypad = fallback.keypad;

    if (xkb_keymap_)
    {
        const xkb_layout_index_t num_layouts = xkb_keymap_num_layouts(xkb_keymap_);
        for (xkb_layout_index_t layout = 0; layout < num_layouts; ++layout)
        {
            const xkb_keysym_t* syms = nullptr;
            const int n = xkb_keymap_key_get_syms_by_level(xkb_keymap_, xkb_keycode_t(evdev_code) + 8, layout, 0, &syms);
            if (n > 0 && syms)
            {
                const Qt::Key k = xkb_sym_to_qt(syms[0]);
                if (k != Qt::Key(0))
                    return k;
            }
        }
    }

    return fallback.key;
}

bool EvdevShortcutManager::ensure_started()
{
    if (!started_)
    {
        started_ = true;
        init_xkb();
        dir_watcher_.addPath(QStringLiteral("/dev/input"));
        scan_devices();
    }
    if (devices_.empty() && !warned_no_access_)
    {
        warned_no_access_ = true;
        qWarning() << "qxt-mini: no readable keyboard evdev devices in /dev/input/event*;"
                   << "global shortcuts on Wayland require 'input' group membership";
    }
    return !devices_.empty();
}

void EvdevShortcutManager::scan_devices()
{
    QDir dir(QStringLiteral("/dev/input"));
    const QStringList entries = dir.entryList({ QStringLiteral("event*") },
                                            QDir::System | QDir::Readable,
                                            QDir::Name);
    for (const QString& name : entries)
    {
        const QString full_path = dir.filePath(name);
        bool already_open = false;
        for (const auto& dev : devices_)
        {
            if (dev && dev->path == full_path)
            {
                already_open = true;
                break;
            }
        }
        if (!already_open)
            open_device(full_path);
    }
}

void EvdevShortcutManager::open_device(const QString& path)
{
    const QByteArray path_bytes = path.toLocal8Bit();
    const int fd = ::open(path_bytes.constData(), O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0)
        return;

    if (!is_keyboard_device(fd))
    {
        ::close(fd);
        return;
    }

    auto dev = std::make_shared<Device>();
    dev->fd = fd;
    dev->path = path;
    dev->notifier = std::make_unique<QSocketNotifier>(fd, QSocketNotifier::Read, this);

    connect(dev->notifier.get(), &QSocketNotifier::activated,
            this, [this, fd] { on_readable(fd); });

    devices_.insert(fd, std::move(dev));
}

void EvdevShortcutManager::close_device(int fd)
{
    auto it = devices_.find(fd);
    if (it == devices_.end())
        return;
    auto dev = it.value();
    devices_.erase(it);
    if (dev)
    {
        dev->notifier.reset();
        if (dev->fd >= 0)
            ::close(dev->fd);
    }
}

void EvdevShortcutManager::on_readable(int fd)
{
    auto it = devices_.find(fd);
    if (it == devices_.end())
        return;
    auto dev = it.value();

    struct input_event ev {};
    while (true)
    {
        const ssize_t n = ::read(fd, &ev, sizeof(ev));
        if (n < 0)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                break;
            close_device(fd);
            return;
        }
        if (n != sizeof(ev))
            break;

        if (ev.type != EV_KEY || ev.value == 2) // ignore non-key and autorepeat
            continue;

        const bool is_down = (ev.value == 1);
        const Qt::KeyboardModifier mod = evdev_mod_bit(ev.code);
        if (mod != Qt::NoModifier)
        {
            if (is_down)
                dev->mods |= mod;
            else
                dev->mods &= ~mod;
            continue;
        }

        bool is_keypad = false;
        const Qt::Key qt_key = translate_key(ev.code, is_keypad);
        if (qt_key == Qt::Key(0))
            continue;

        Qt::KeyboardModifiers combined_mods = Qt::NoModifier;
        for (const auto& d : devices_)
        {
            if (d)
                combined_mods |= d->mods;
        }
        if (is_keypad)
            combined_mods |= Qt::KeypadModifier;

        QxtGlobalShortcutPrivate::activateShortcut(quint32(qt_key), quint32(combined_mods), is_down);
    }
}

#endif // __linux__
