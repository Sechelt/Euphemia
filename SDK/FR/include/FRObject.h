#ifndef H_FRObject
#define H_FRObject

#include <AWObject.h>

class FRForm;
class FRFormEditorCanvas;

/***************************************************************************************
 * WRAPPERS
 *
 * These represent the objects on the form.
 * These allow us to manage the objects even when no form editor is open.
 * These allow integration into the ADObject based object data.
 *
 * Object browser (AWTreeWidget) should show the parent/child relationship just as they are in Qt.
 *
 * This means that FRWidget does not become a child of a FRLayout when added to it. The FRWidget
 * becomes a child of the FRLayout parent 'widget' (always FRForm - even when layouts nested).
 *
 * 1 QLayout::addWidget( QWidget *2 )       : 1 becomes a child of 2->parentWidget()
 * 1 QLayout::addLayout( QLayout *2 )       : 2 becomes a child of 1
 * 1 QWidget::setLayout( QLayout *2 )       : 1 takes ownership of 2 (2 becomes a child of 1 ??) and widget can only have 0-1 layout.
 *
 * OBJECT           WRAPPER         CREATED BY/PARENT       IN OBJECT BROWSER
 * ---------------------------------------------------------------------------
 * QLayout          FRLayout        FRForm, FRLayout        Yes
 * QLayoutItem      FRLayoutItem    FRLayout                Yes (could add special folder to group by row for nonlinear layouts)  
 * QWidget          FRWidget        FRForm                  Yes
 *
 ***************************************************************************************/

// base for all children of FRForm
class FRObject : public AWObject /* not ADObject because we want to use AWTreeWidget */
{
    Q_OBJECT
public:

    explicit FRObject( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRObject();

    virtual QString         getFriendlyClassName() override { return tr( "Object" ); }
    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;

protected:
    FRForm *pForm;
};

// base for objects which reside on form/widget/dialog when editor opened (widgets/layouts)
class FRCanvas : public FRObject
{
    Q_OBJECT
public:

    explicit FRCanvas( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRCanvas();

    virtual void setPos( const QPoint &point ) = 0;      
    virtual void setGeometry( const QRect &r ) = 0;
    virtual void setVisible( bool ) = 0;

    virtual QString         getFriendlyClassName() override { return tr( "Canvas Object" ); }
    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual QObject *       getObject() { return pObject; }
    virtual QRect           getGeometry() { return r; }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) = 0;
    virtual void doDeleteObject();

protected:
    QRect       r;
    QObject *   pObject = nullptr;          /*!< the object on the canvas when editing ie QWidget or QLayout                                */
};

// base for objects which are widgets
class FRWidget : public FRCanvas
{
    Q_OBJECT
public:

    explicit FRWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRWidget();

    virtual void setPos( const QPoint &point ) override;      
    virtual void setGeometry( const QRect &r ) override;
    virtual void setVisible( bool ) override;

    virtual QString getFriendlyClassName() override { return tr( "Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};

#endif


