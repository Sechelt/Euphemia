#ifndef H_WSizeIncrementWidget
#define H_WSizeIncrementWidget

#include "W.h"

class WSizeIncrementWidgetInt : public QWidget
{
    Q_OBJECT
public:
    WSizeIncrementWidgetInt( const QSize &size, QWidget *pParent, bool bToolBar = false );

    void setValue( const QSize &size );

    QSize getValue();

signals:
    void signalChanged( const QSize &size );

public slots:
    void slotValue( const QSize &size );

protected:
    QSpinBox *pSpinBoxWidth;
    QSpinBox *pSpinBoxHeight;

protected slots:
    void slotChanged();
};

#endif
