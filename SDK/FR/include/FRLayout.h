#ifndef H_FRLayout
#define H_FRLayout

#include "FRObject.h"

class FRLayout : public FRCanvas
{
    Q_OBJECT
public:

    explicit FRLayout( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayout();

    virtual void setGeometry( const QRect &rect ) override;
    virtual void setTarget( bool b  ) { bTarget = b; }

    virtual QString getFriendlyClassName() override { return tr( "Layout" ); }
    virtual QRect   getGeometry();
    virtual QPoint  getDropPoint( const QPoint &pointPos ) = 0;                 // point to paint indicator, null = pointPos not viable
    virtual QLayout *getLayout() override;

    virtual bool doDrop( FRCanvas *p, const QPoint &pointDropPoint ) = 0;       // add canvas object to layout at given getDropPoint

    virtual bool isTarget() { return bTarget; }

public slots:
    virtual void slotGeometry( const QRect &r ) override;

    virtual void doPostCreateObject();
//    virtual bool eventFilter( QObject *pObject, QEvent *pEvent ) override;

protected:
    bool        bTarget = false;
    QWidget *   pWidget = nullptr;     // top level layouts use this so they are not parent-less
};

#endif


