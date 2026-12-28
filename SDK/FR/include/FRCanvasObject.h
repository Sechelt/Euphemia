#ifndef H_FRObjectCanvas
#define H_FRObjectCanvas

#include "FRObject.h"

class FRLayout;

// base for objects which reside on form/widget/dialog when editor opened (widgets/layouts)
class FRCanvasObject : public FRObject
{
    Q_OBJECT
public:
    explicit FRCanvasObject( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRCanvasObject();

    virtual void setGeometry( const QRect &r ) = 0;
    virtual void setGeometryByLayout( const QRect &r ); // called when layout changes geometry
    virtual void setVisible( bool ) = 0;
    virtual void setLayout( FRLayout *p ) { pLayout = p; }

    virtual QString         getFriendlyClassName() override { return tr( "Canvas Object" ); }
    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual QRect           getGeometry()       { return r;                 }
    virtual QObject *       getObject()         { return pObject;           }
    virtual FRLayout *      getLayout()         { return pLayout; }

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool doLoad( QDomElement *pdomElem ) override;
    virtual void doCreateObject( FRFormEditorCanvas *pParent ) = 0;
    virtual void doDeleteObject();

    virtual bool isRoot()       { return false;                         }
    virtual bool isTarget()     { return false;                         }
    virtual bool isManaged()    { return ( inLayout() || isRoot() );    }
    virtual bool inLayout()     { return getLayout(); }

signals:
    void signalChangedGeometry( const QRect & );

public slots:
    virtual void slotGeometry( const QRect &r ) = 0;

protected:
    QRect       r;
    QObject *   pObject = nullptr;          /*!< the object on the canvas when editing ie QWidget or QLayout                    */
    FRLayout *  pLayout = nullptr;          /*!< the layout we are in or nullptr (if this=layout then =this->parent)            */
};

#endif


