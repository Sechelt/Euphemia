#ifndef H_FRLayout
#define H_FRLayout

#include "FRCanvasObject.h"

class FRLayout : public FRCanvasObject
{
    Q_OBJECT
public:

    explicit FRLayout( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayout();

    virtual void setGeometry( const QRect &rect ) override;
    virtual void setRoot( bool b = true ) { bRoot = b; }
    virtual void setTarget( bool b  ) { bTarget = b; }

    virtual QString     getFriendlyClassName() override { return tr( "Layout" ); }
    virtual QMenu *     getContextMenu( QWidget * );
    virtual QPoint      getDropPoint( const QPoint &pointPos ) = 0;             /*!< nearest viable drop point, null = pointPos not viable  */
    virtual QPoint      getDropIndex( const QPoint &pointDropPoint ) = 0;       /*!< get col/x,row/y to insert into layout                  */

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool doLoad( QDomElement *pdomElem ) override;

    virtual bool doDrop( FRCanvasObject *p, const QPoint &pointDropPoint ) = 0;       /*!< add canvas object to layout at given getDropPoint      */
    virtual bool doTake( FRCanvasObject *p ) = 0;                                     /*!< remove canvas object from layout                       */

    virtual bool isRoot() override       { return bRoot;                         }
    virtual bool isTarget() override     { return bTarget;                       }
    virtual bool isManaged() override    { return ( inLayout() || isRoot() );    }

public slots:
    virtual void slotGeometry( const QRect &r ) override;

    virtual void doPostCreateObject( FRFormEditorCanvas *pParent );

protected:
    QWidget *   pWidget     = nullptr;      /*!< background widget when a 'floating' layout                                             */
    bool        bRoot       = false;        /*!< top-level layout - we can have exactly 1 of these                                      */
    bool        bTarget     = false;        /*!< layout we can drop stuff on - we can have 0-1 of these and it can be any layout        */
};

#endif


