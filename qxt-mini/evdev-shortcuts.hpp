#pragma once

#ifdef __linux__

#include <QObject>
#include <QSocketNotifier>
#include <QFileSystemWatcher>
#include <QHash>
#include <Qt>
#include <memory>

struct xkb_context;
struct xkb_keymap;

class EvdevShortcutManager final : public QObject
{
public:
    static EvdevShortcutManager& instance();

    bool ensure_started();
    bool has_devices() const { return !devices_.empty(); }

private:
    explicit EvdevShortcutManager(QObject* parent = nullptr);
    ~EvdevShortcutManager() override;

    void init_xkb();
    Qt::Key translate_key(quint16 evdev_code, bool& is_keypad) const;
    void scan_devices();
    void open_device(const QString& path);
    void close_device(int fd);
    void on_readable(int fd);

    struct Device
    {
        int fd = -1;
        QString path;
        std::unique_ptr<QSocketNotifier> notifier;
        Qt::KeyboardModifiers mods = Qt::NoModifier;
    };

    QHash<int, std::shared_ptr<Device>> devices_;
    QFileSystemWatcher dir_watcher_;
    xkb_context* xkb_ctx_ = nullptr;
    xkb_keymap* xkb_keymap_ = nullptr;
    bool started_ = false;
    bool warned_no_access_ = false;
};

#endif // __linux__
