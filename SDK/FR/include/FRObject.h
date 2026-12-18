#ifndef H_FRObject
#define H_FRObject

#include <DRectangle.h>

class FRGraphicsProxyObject;
class FRForm;
class FRForm2;

class FRObject : public DRectangle
{
    Q_OBJECT
public:

    explicit FRObject( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRObject();

    virtual void setSize( const QSizeF &size ) override;
    virtual void setSizeHint( const QSizeF & ) override;
    virtual void setSizeConstraints( const QSizeF &sizeMin, const QSizeF &sizeMax ) override;

    virtual AWPropWidget *      getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual const QMetaObject * getMetaObject();
    virtual QWidget *           getWidget();
    virtual QSizeF              getSizeHint() override;
    virtual QSizeF              getSizeMinimum() override;
    virtual QSizeF              getSizeMaximum() override;

protected slots:
//    virtual void slotSize( const QSizeF &size );
    virtual void slotSizeHint( const QSizeF & ) override;
    virtual void slotSizeConstraints( const QSizeF &, const QSizeF & ) override;

protected:
    virtual void doResize( DHandle *pHandle, const QPointF &pointScenePos );
    virtual void doInitResize();                                            
    virtual void doSyncResize();                                            
};

class FRObjectWidget : public QWidget
{
    Q_OBJECT
public:
    FRObjectWidget( FRObject *pObject, QWidget *pParent );
    virtual ~FRObjectWidget();

protected:
    FRObject *          pObject;
};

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
class FRForm2EditorCanvas;

// base for all children of FRForm2
class FRObject2 : public AWObject /* not ADObject because we want to use AWTreeWidget */
{
    Q_OBJECT
public:

    explicit FRObject2( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2();

    virtual QString         getFriendlyClassName() override { return tr( "Object" ); }
    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;

protected:
    FRForm2 *pForm;
};

// base for objects which reside on canvas when editor opened
class FRObject2Canvas : public FRObject2
{
    Q_OBJECT
public:

    explicit FRObject2Canvas( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2Canvas();

    virtual void setPos( const QPoint &point ) = 0;      
    virtual void setGeometry( const QRect &r ) = 0;
    virtual void setVisible( bool ) = 0;

    virtual QString         getFriendlyClassName() override { return tr( "Canvas Object" ); }
    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual QObject *       getObject() { return pObject; }
    virtual QRect           getGeometry() { return r; }

    virtual void doCreateObject( FRForm2EditorCanvas *pParent ) = 0;
    virtual void doDeleteObject();

protected:
    QRect       r;
    QObject *   pObject = nullptr;          /*!< the object on the canvas when editing ie QWidget or QLayout                                */
};

/*
class FRObject2Layout : public FRObject2
{
    Q_OBJECT
public:

    explicit FRObject2Layout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2Layout();

    virtual QString getFriendlyClassName() override { return tr( "Layout" ); }
};

class FRObject2BoxLayout : public FRObject2Layout
{
    Q_OBJECT
public:

    explicit FRObject2BoxLayout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2BoxLayout();

    virtual QString getFriendlyClassName() override { return tr( "Box Layout" ); }
};

class FRObject2FormLayout : public FRObject2Layout
{
    Q_OBJECT
public:

    explicit FRObject2FormLayout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2FormLayout();

    virtual QString getFriendlyClassName() override { return tr( "Form Layout" ); }
};

class FRObject2GridLayout : public FRObject2Layout
{
    Q_OBJECT
public:

    explicit FRObject2GridLayout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2GridLayout();

    virtual QString getFriendlyClassName() override { return tr( "Grid Layout" ); }
};

class FRObject2StackedLayout : public FRObject2Layout
{
    Q_OBJECT
public:

    explicit FRObject2StackedLayout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2StackedLayout();

    virtual QString getFriendlyClassName() override { return tr( "Stacked Layout" ); }
};

class FRObject2HBoxLayout : public FRObject2BoxLayout
{
    Q_OBJECT
public:

    explicit FRObject2HBoxLayout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2HBoxLayout();

    virtual QString getFriendlyClassName() override { return tr( "Horizontal Box Layout" ); }
};

class FRObject2VBoxLayout : public FRObject2BoxLayout
{
    Q_OBJECT
public:

    explicit FRObject2VBoxLayout( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2VBoxLayout();

    virtual QString getFriendlyClassName() override { return tr( "Vertical Box Layout" ); }
};
*/

class FRObject2Widget : public FRObject2Canvas
{
    Q_OBJECT
public:

    explicit FRObject2Widget( FRForm2 *pForm, const QString &stringName = QString() );
    virtual ~FRObject2Widget();

    virtual void setPos( const QPoint &point ) override;      
    virtual void setGeometry( const QRect &r ) override;
    virtual void setVisible( bool ) override;

    virtual QString getFriendlyClassName() override { return tr( "Widget" ); }

    virtual void doCreateObject( FRForm2EditorCanvas *pParent ) override;
};

#endif


