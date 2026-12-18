#include <QStylePlugin>
#include "win10style.h"

class Windows10StylePlugin : public QStylePlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QStyleFactoryInterface_iid FILE "windows10.json")
public:
    QStyle *create(const QString &key) override
    {
        if (key.compare(QLatin1String("windows10"), Qt::CaseInsensitive) == 0)
            return new Win10::Style(false);
        if (key.compare(QLatin1String("windows10dark"), Qt::CaseInsensitive) == 0)
            return new Win10::Style(true);
        return nullptr;
    }
};

#include "plugin.moc"
