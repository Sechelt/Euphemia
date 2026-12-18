#include "LibInfo.h"
#include "FRForm.h"

#include <AWPanWidget.h>
#include <AWPalWidget.h>
#include <AWTreeWidget.h>

#include <DGraphicsSceneProxy.h>

#include "FRGraphicsProxyObject.h"

#include "FRFormEditorWidget.h"
#include "FRFormPalWidget.h"
#include "FRObject.h"
#include "FRCalendarWidget.h" 
#include "FRCheckBox.h" 
#include "FRComboBox.h" 
#include "FRDateEdit.h" 
#include "FRDateTimeEdit.h" 
#include "FRDial.h" 
#include "FRDialogButtonBox.h" 
#include "FRDoubleSpinBox.h" 
#include "FRFrame.h" 
#include "FRGroupBox.h" 
#include "FRHorizontalScrollBar.h" 
#include "FRHorizontalSlider.h" 
#include "FRLabel.h" 
#include "FRLCDNumber.h" 
#include "FRLineEdit.h" 
#include "FRListWidget.h" 
#include "FROpenGLWidget.h" 
#include "FRPlainTextEdit.h" 
#include "FRProgressBar.h" 
#include "FRPushButton.h" 
#include "FRRadioButton.h" 
#include "FRScrollArea.h" 
#include "FRSpinBox.h" 
#include "FRStackedWidget.h" 
#include "FRTableWidget.h" 
#include "FRTabWidget.h" 
#include "FRTextBrowser.h" 
#include "FRTextEdit.h" 
#include "FRTimeEdit.h" 
#include "FRToolBox.h" 
#include "FRToolButton.h" 
#include "FRTreeWidget.h" 
#include "FRVerticalScrollBar.h" 
#include "FRVerticalSlider.h"

FRForm::FRForm( ADObject *pParent, const QString &stringName )
    : DDiagram( pParent, stringName )
{
    // widgets
    mapMeta.insert( "FRCalendarWidget", ADMeta( QIcon(":FR/CalendarWidget"), "FRCalendarWidget", "Calendar Widget" ) );
    mapMeta.insert( "FRCheckBox", ADMeta( QIcon(":FR/CheckBox"), "FRCheckBox", "Check Box" ) );
    mapMeta.insert( "FRComboBox", ADMeta( QIcon(":FR/ComboBox"), "FRComboBox", "Combo Box" ) );
    mapMeta.insert( "FRDateEdit", ADMeta( QIcon(":FR/DateEdit"), "FRDateEdit", "Date Edit" ) );
    mapMeta.insert( "FRDateTimeEdit", ADMeta( QIcon(":FR/DateTimeEdit"), "FRDateTimeEdit", "Date Time Edit" ) );
    mapMeta.insert( "FRDial", ADMeta( QIcon(":FR/Dial"), "FRDial", "Dial" ) );
    mapMeta.insert( "FRDialogButtonBox", ADMeta( QIcon(":FR/DialogButtonBox"), "FRDialogButtonBox", "Dialog Button Box" ) );
    mapMeta.insert( "FRDoubleSpinBox", ADMeta( QIcon(":FR/DoubleSpinBox"), "FRDoubleSpinBox", "Double Spin Box" ) );
    mapMeta.insert( "FRFrame", ADMeta( QIcon(":FR/Frame"), "FRFrame", "Frame" ) );
    mapMeta.insert( "FRGroupBox", ADMeta( QIcon(":FR/GroupBox"), "FRGroupBox", "Group Box" ) );
    mapMeta.insert( "FRHorizontalScrollBar", ADMeta( QIcon(":FR/ScrollBarH"), "FRHorizontalScrollBar", "Horizontal Scroll Bar" ) );
    mapMeta.insert( "FRHorizontalSlider", ADMeta( QIcon(":FR/SliderH"), "FRHorizontalSlider", "Horizontal Slider" ) );
    mapMeta.insert( "FRLabel", ADMeta( QIcon(":FR/Label"), "FRLabel", "Label" ) );
    mapMeta.insert( "FRLCDNumber", ADMeta( QIcon(":FR/LCDNumber"), "FRLCDNumber", "LCD Number" ) );
    mapMeta.insert( "FRLineEdit", ADMeta( QIcon(":FR/LineEdit"), "FRLineEdit", "Line Edit" ) );
    mapMeta.insert( "FRListWidget", ADMeta( QIcon(":FR/ListWidget"), "FRListWidget", "List Widget" ) );
    mapMeta.insert( "FROpenGLWidget", ADMeta( QIcon(":FR/OpenGLWidget"), "FROpenGLWidget", "OpenGL Widget" ) );
    mapMeta.insert( "FRPlainTextEdit", ADMeta( QIcon(":FR/PlainTextEdit"), "FRPlainTextEdit", "Plain Text Edit" ) );
    mapMeta.insert( "FRProgressBar", ADMeta( QIcon(":FR/ProgressBar"), "FRProgressBar", "Progress Bar" ) );
    mapMeta.insert( "FRPushButton", ADMeta( QIcon(":FR/PushButton"), "FRPushButton", "Push Button" ) );
    mapMeta.insert( "FRRadioButton", ADMeta( QIcon(":FR/RadioButton"), "FRRadioButton", "Radio Button" ) );
    mapMeta.insert( "FRScrollArea", ADMeta( QIcon(":FR/ScrollArea"), "FRScrollArea", "Scroll Area" ) );
    mapMeta.insert( "FRSpinBox", ADMeta( QIcon(":FR/SpinBox"), "FRSpinBox", "Spin Box" ) );
    mapMeta.insert( "FRStackedWidget", ADMeta( QIcon(":FR/StackedWidget"), "FRStackedWidget", "Stacked Widget" ) );
    mapMeta.insert( "FRTableWidget", ADMeta( QIcon(":FR/TableWidget"), "FRTableWidget", "Table Widget" ) );
    mapMeta.insert( "FRTabWidget", ADMeta( QIcon(":FR/TabWidget"), "FRTabWidget", "Tab Widget" ) );
    mapMeta.insert( "FRTextBrowser", ADMeta( QIcon(":FR/TextBrowser"), "FRTextBrowser", "Text Browser" ) );
    mapMeta.insert( "FRTextEdit", ADMeta( QIcon(":FR/TextEdit"), "FRTextEdit", "Text Edit" ) );
    mapMeta.insert( "FRTimeEdit", ADMeta( QIcon(":FR/TimeEdit"), "FRTimeEdit", "Time Edit" ) );
    mapMeta.insert( "FRToolBox", ADMeta( QIcon(":FR/ToolBox"), "FRToolBox", "Tool Box" ) );
    mapMeta.insert( "FRToolButton", ADMeta( QIcon(":FR/ToolButton"), "FRToolButton", "Tool Button" ) );
    mapMeta.insert( "FRTreeWidget", ADMeta( QIcon(":FR/TreeWidget"), "FRTreeWidget", "Tree Widget" ) );
    mapMeta.insert( "FRVerticalScrollBar", ADMeta( QIcon(":FR/VerticalScrollBar"), "FRVerticalScrollBar", "Vertical Scroll Bar" ) );
    mapMeta.insert( "FRVerticalSlider", ADMeta( QIcon(":FR/VerticalSlider"), "FRVerticalSlider", "Vertical Slider" ) );

    pen = QPen();
    pen.setWidth( 0 );
    brush = QBrush();
}

FRForm::~FRForm()
{
}

QPixmap FRForm::getIcon()
{
    return QPixmap( ":FR/Form" );
}

ADObject *FRForm::getObject( const QString &s, ADObject * )
{
    FRObject *p = nullptr;

    // translate any alias
    QString stringClass = getClass( s );

    DGraphicsProxyItem *pProxy = nullptr;

    if ( stringClass == "FRCalendarWidget" )
    {
        p = new FRCalendarWidget( this );
    }
    else if ( stringClass == "FRCheckBox" )
    {
        p = new FRCheckBox( this );
    }
    else if ( stringClass == "FRComboBox" )
    {
        p = new FRComboBox( this );
    }
    else if ( stringClass == "FRDateEdit" )
    {
        p = new FRDateEdit( this );
    }
    else if ( stringClass == "FRDateTimeEdit" )
    {
        p = new FRDateTimeEdit( this );
    }
    else if ( stringClass == "FRDial" )
    {
        p = new FRDial( this );
    }
    else if ( stringClass == "FRDialogButtonBox" )
    {
        p = new FRDialogButtonBox( this );
    }
    else if ( stringClass == "FRDoubleSpinBox" )
    {
        p = new FRDoubleSpinBox( this );
    }
    else if ( stringClass == "FRFrame" )
    {
        p = new FRFrame( this );
    }
    else if ( stringClass == "FRGroupBox" )
    {
        p = new FRGroupBox( this );
    }
    else if ( stringClass == "FRHorizontalScrollBar" )
    {
        p = new FRHorizontalScrollBar( this );
    }
    else if ( stringClass == "FRHorizontalSlider" )
    {
        p = new FRHorizontalSlider( this );
    }
    else if ( stringClass == "FRLabel" )
    {
        p = new FRLabel( this );
    }
    else if ( stringClass == "FRLCDNumber" )
    {
        p = new FRLCDNumber( this );
    }
    else if ( stringClass == "FRLineEdit" )
    {
        p = new FRLineEdit( this );
    }
    else if ( stringClass == "FRListWidget" )
    {
        p = new FRListWidget( this );
    }
    else if ( stringClass == "FROpenGLWidget" )
    {
        p = new FROpenGLWidget( this );
    }
    else if ( stringClass == "FRPlainTextEdit" )
    {
        p = new FRPlainTextEdit( this );
    }
    else if ( stringClass == "FRProgressBar" )
    {
        p = new FRProgressBar( this );
    }
    else if ( stringClass == "FRPushButton" )
    {
        p = new FRPushButton( this );
    }
    else if ( stringClass == "FRRadioButton" )
    {
        p = new FRRadioButton( this );
    }
    else if ( stringClass == "FRScrollArea" )
    {
        p = new FRScrollArea( this );
    }
    else if ( stringClass == "FRSpinBox" )
    {
        p = new FRSpinBox( this );
    }
    else if ( stringClass == "FRStackedWidget" )
    {
        p = new FRStackedWidget( this );
    }
    else if ( stringClass == "FRTableWidget" )
    {
        p = new FRTableWidget( this );
    }
    else if ( stringClass == "FRTabWidget" )
    {
        p = new FRTabWidget( this );
    }
    else if ( stringClass == "FRTextBrowser" )
    {
        p = new FRTextBrowser( this );
    }
    else if ( stringClass == "FRTextEdit" )
    {
        p = new FRTextEdit( this );
    }
    else if ( stringClass == "FRTimeEdit" )
    {
        p = new FRTimeEdit( this );
    }
    else if ( stringClass == "FRToolBox" )
    {
        p = new FRToolBox( this );
    }
    else if ( stringClass == "FRToolButton" )
    {
        p = new FRToolButton( this );
    }
    else if ( stringClass == "FRTreeWidget" )
    {
        p = new FRTreeWidget( this );
    }
    else if ( stringClass == "FRVerticalScrollBar" )
    {
        p = new FRVerticalScrollBar( this );
    }
    else if ( stringClass == "FRVerticalSlider" )
    {
        p = new FRVerticalSlider( this );
    }
    
    if ( !p ) return DDiagram::getObject( stringClass );

    // provide a two-way interface to the scene via a proxy
    pProxy = new FRGraphicsProxyObject( p );
    pProxy->doCreateGraphicsObject();
    pProxy->setScene( pScene );
    p->setProxy( pProxy );
    p->setPos( QPointF( pScene->width() / 2, pScene->height() / 2 ) ); // to pos when created by AWFactoryWidget

    // announce the birth of a new child
    emit signalCreated( p );    
    emit signalCreated( this, p );
    // set parent modified by default (can be set back if this is a load)           
    setModified();              

    // the caller should doConnect to a model ASAP
    return (ADObject*)p;
}

bool FRForm::slotOpenEditor()
{
    if ( pEditorWidget ) return true;

    // create view
    FRFormEditorWidget *p;
    pEditorWidget = p = new FRFormEditorWidget( this, getEditorWidgetParent() );

    if ( isCrossHairs() ) doCreateCrossHairs();

    emit signalEditorOpened( pEditorWidget );
    emit signalEditorOpened( this, pEditorWidget );

    return true;
}

/*!
 * \brief Return the proxy item. 
 *  
 * We override DDiagram::getProxy() because we need to account for FRGraphicsObject. 
 * 
 * \author pharvey (11/27/20)
 * 
 * \param p 
 * 
 * \return DGraphicsProxyItem* 
 */
DGraphicsProxyItem *FRForm::getProxy( QGraphicsObject *p )
{
    if ( !p ) return nullptr;
    if ( p->inherits( "DGraphicsObject" ) ) return ((DGraphicsObject*)p)->getProxy();
    if ( p->inherits( "FRGraphicsObject" ) ) return ((FRGraphicsObject*)p)->getProxy();

    return nullptr;
}

/*************************************************************************************************
 *
 *************************************************************************************************/
FRForm2::FRForm2( ADObject *pParent, const QString &stringName )
    : AWObject( pParent, stringName )
{
    bCanCreateEditor = true; // is this being used?

    // meta for object factory (getObject())
    mapMeta.clear();
    mapMeta.insert( "FRLabel", ADMeta( QIcon(":FR/Label"), "FRLabel", "Label" ) );

    pSelectionManager = new ADObjectSelectionManager( this );
    connect( pSelectionManager, SIGNAL(signalChangedSelection()), SLOT(slotChangedSelection()) );
}

FRForm2::~FRForm2()
{
}

QPixmap FRForm2::getIcon()
{
    return QPixmap( ":FR/Form" );
}

ADObject *FRForm2::getObject( const QString &s, ADObject * )
{
    FRObject2 *p = nullptr;

    // translate any alias
    QString stringClass = getClass( s );

    if ( stringClass == "FRLabel" )
    {
        p = new FRObject2Label( this, tr("Label:") );
    }

    if ( !p ) return nullptr;

    if ( p->inherits( "FRObject2Canvas" ) && isEditor() )
    {
        FRForm2EditorWidget *pEditor = (FRForm2EditorWidget*)getEditorWidget();
        FRForm2EditorCanvas *pCanvas = pEditor->getCanvas();
        ((FRObject2Canvas*)p)->doCreateObject( pCanvas );
    }

    // announce the birth of a new child
    emit signalCreated( p );    
    emit signalCreated( this, p );

    return p;
}

QMenu *FRForm2::getContextMenu( QWidget *pParent )
{
    QMenu *     pMenu   = AWObject::getContextMenu( pParent );
    QAction *   pAction;

    // add our stuff at the top of the menu = reverse order
    pAction = pMenu->insertSeparator( pMenu->actions().first() );

    if ( isEditor() )
    {
        pAction = new QAction( QPixmap(), tr("Close Editor"), this );
        connect( pAction, SIGNAL(triggered()), SLOT(slotCloseEditor()) );
        pMenu->insertAction( pMenu->actions().first(), pAction );
    }
    else
    {
        pAction = new QAction( QPixmap(), tr("Open Editor"), this );
        connect( pAction, SIGNAL(triggered()), SLOT(slotOpenEditor()) );
        pMenu->insertAction( pMenu->actions().first(), pAction );
    }

    return pMenu; // caller invokes and then deletes
}

bool FRForm2::doDragEnter( QDragEnterEvent *pEvent )
{
    const QMimeData *pMime = pEvent->mimeData();
    QPoint point = pEvent->position().toPoint();

    if ( canDrop( pMime, point ) )
    {
        slotSelectNone();

        // indicate drop target 

        return true;
    }
    return false;
}

bool FRForm2::doDragMove( QDragMoveEvent *pEvent )
{
    const QMimeData *pMime = pEvent->mimeData();
    QPoint point = pEvent->position().toPoint();

    // turn off any indication of drop target

    if ( !canDrop( pMime, point ) ) return false;

    // indicate drop target 

    return true;
}

bool FRForm2::doDrop( QDropEvent *pEvent )
{
    const QMimeData *pMime = pEvent->mimeData();
    QPoint point = pEvent->position().toPoint();

    // validate
    if ( !canDrop( pMime, point ) ) return false;

    ADObject *p = nullptr;

    if ( pMime->hasFormat( "application/vnd.CBD.Class" ) )
    {
        QString stringClass = QString::fromUtf8( pMime->data( "application/vnd.CBD.Class" ) );
        p = getObject( stringClass );
    }
    else if ( pMime->hasFormat( "application/vnd.CBD.ClassPointer" ) )
    {
        QString stringData = QString::fromUtf8( pMime->data( "application/vnd.CBD.ClassPointer" ) );
        QStringList listStrings = stringData.split( ',', Qt::KeepEmptyParts );
        QString stringClass     = listStrings.first();
        QString stringPointer   = listStrings.last();
        // is it a class we can create (ie so we can Adopt/AdoptCopy)?
printf( "[PAH][%s][%s][%d] ToDo: Adopt/AdoptCopy. Creating an empty object of specified class.\n", __FILE__, __FUNCTION__, __LINE__ );
        p = getObject( stringClass );
    }
    else if ( pMime->hasFormat( "application/vnd.CBD.AWTreeWidgetObject" ) )
    {
        // unpack mime data
        QByteArray ba = pMime->data( "application/vnd.CBD.AWTreeWidgetObject" );
        AWTreeWidgetObject *pItem = nullptr;
        if ( ba.size() >= static_cast<qsizetype>(sizeof(pItem)) ) 
        {
            std::memcpy( &pItem, ba.constData(), sizeof(pItem) );
        }
        Q_ASSERT( pItem );

        AWObject *pObject = pItem->getObject();
        Q_ASSERT( pObject );

printf( "[PAH][%s][%s][%d] ToDo: Adopt/AdoptCopy. Creating an empty object of specified class.\n", __FILE__, __FUNCTION__, __LINE__ );
        p = getObject( pItem->getObject()->metaObject()->className() );
    }
    else if ( pMime->hasFormat( "image/png" ) )
    {
printf( "[PAH][%s][%s][%d] ToDo: Create label to show image.\n", __FILE__, __FUNCTION__, __LINE__ );
return false;
/*
        p = getObject( "DBitmap" ); Q_ASSERT( p );
        DBitmap *   pBitmap = (DBitmap*)p;
        QByteArray  ba = pMime->data( "image/png" );
        QPixmap pixmap;
        if ( pixmap.loadFromData( ba ) )
            pBitmap->slotPixmap( pixmap );
        else
            printf( "[PAH][%s][%s][%d] Mime 'image/png' could not be loaded.\n", __FILE__, __FUNCTION__, __LINE__ );
*/
    }
    else if ( pMime->hasFormat( "image/svg+xml" ) )
    {
printf( "[PAH][%s][%s][%d] ToDo: Create something to show svg.\n", __FILE__, __FUNCTION__, __LINE__ );
return false;
/*
        p = getObject( "DVector" ); Q_ASSERT( p );
        DVector *   pVector = (DVector*)p;
        QByteArray  ba = pMime->data( "image/svg+xml" );
        pVector->slotVector( ba );
*/
    }

    //
    slotSelectNone();
    if ( !p ) return false;
    if ( p->inherits( "FRObject2Canvas" ) )
    {
        FRObject2Canvas *pObjectCanvas = (FRObject2Canvas*)p;
        pObjectCanvas->setPos( point );
        pObjectCanvas->setVisible( true );
    }
    getSelectionManager()->setSelected( p, true );

    return true;
}

void FRForm2::doPaintOverlay( QPainter *pPainter )
{
    QPen pen( Qt::magenta );
    pPainter->setPen( pen );
    
    QList<ADObject*> l = getSelectionManager()->getSelected();
    for ( ADObject *p : l )
    {
        if ( p->inherits( "FRObject2Canvas" ) )
        {
            FRObject2Canvas *pObject = (FRObject2Canvas*)p;
            pPainter->drawRect( pObject->getGeometry() ); 
        }
    }
}

bool FRForm2::slotOpenEditor()
{
    if ( pEditorWidget ) return true;

    // create view
    FRForm2EditorWidget *pEditor;
    pEditorWidget = pEditor = new FRForm2EditorWidget( this, getEditorWidgetParent() );

    // load the view
    // top level children works for all but nested layouts so FRLayout::doCreateObject() should do their children
    QList<ADObject*> listChildren = getObjects( QString(), QString(), QString() );                                            
    for ( ADObject *pChild : listChildren )
    {
        if ( pChild->inherits( "FRObject2Canvas" ) )
        {
            ((FRObject2Canvas *)pChild)->doCreateObject( pEditor->getCanvas() );
        }
    }                           

    // let world know we have created the editor so any prep can happen
    emit signalEditorOpened( pEditorWidget );       // for those that connected directly to this
    emit signalEditorOpened( this, pEditorWidget ); // echo up

    return true;
}

bool FRForm2::slotCloseEditor()
{
    // no editor? nothing to do here
    if ( !pEditorWidget ) return false;

    // let world know we are going to delete the editor so any prep can happen
    emit signalEditorClosing( this, pEditorWidget );    // echo up
    emit signalEditorClosing( pEditorWidget );          // for those that connected directly to this

    // clean up
    // top level children works for all but nested layouts so FRLayout::doDeleteObject() should do their children
    QList<ADObject*> listChildren = getObjects( QString(), QString(), QString() );                                            
    for ( ADObject *pChild : listChildren )
    {
        if ( pChild->inherits( "FRObject2Canvas" ) )
        {
            ((FRObject2Canvas*)pChild)->doDeleteObject();                                                                                                                                  
        }
    }                           
                                                                                                           
    // delete the editor
    delete pEditorWidget;
    pEditorWidget = nullptr;

    return true;
}

void FRForm2::slotSelectAll()
{
    pSelectionManager->doSelectAll();
}

void FRForm2::slotSelectNone()
{
    pSelectionManager->doSelectNone();
}

bool FRForm2::canDrop( const QMimeData *pMime, const QPoint &point )
{
    Q_UNUSED(point);

    // this for a drag from WIconWidget (used to present a pallette of class icons)
    // contains text which is a class name (the user friendly version of a class name)
    if ( pMime->hasFormat( "application/vnd.CBD.Class" ) )
    {
        QString stringClass = QString::fromUtf8( pMime->data( "application/vnd.CBD.Class" ) );
        // verify we can instantiate the class
        if ( getClasses( true ).contains( stringClass ) ) return true;
        return false;
    }

    // text containing "ClassName,ObjectPointer" where ObjectPointer is in format of a number
    if ( pMime->hasFormat( "application/vnd.CBD.ClassPointer" ) )
    {
        QString stringData = QString::fromUtf8( pMime->data( "application/vnd.CBD.ClassPointer" ) );
        QStringList listStrings = stringData.split( ',', Qt::KeepEmptyParts ); // keep empty parts so we can better validate
        if ( listStrings.count() != 2 )
        {
            printf( "[PAH][%s][%s][%d] Mime 'application/vnd.CBD.ClassPointer' has %lld elements and expected 2.\n", __FILE__, __FUNCTION__, __LINE__, listStrings.count() );
            printf( "[PAH][%s][%s][%d] Mime value [%s]\n", __FILE__, __FUNCTION__, __LINE__, pMime->text().toUtf8().constData() );
            return false;
        }
        QString stringClass     = listStrings.first();
        QString stringPointer   = listStrings.last();
        if ( stringClass.isEmpty() )
        {
            printf( "[PAH][%s][%s][%d] Mime 'application/vnd.CBD.ClassPointer' has an empty class.\n", __FILE__, __FUNCTION__, __LINE__ );
            return false;
        }
        if ( stringPointer.isEmpty() )
        {
            printf( "[PAH][%s][%s][%d] Mime 'application/vnd.CBD.ClassPointer' has an empty pointer.\n", __FILE__, __FUNCTION__, __LINE__ );
            return false;
        }
        // is it a class we can create (ie so we can Adopt/AdoptCopy)?
        return getClasses( true ).contains( stringClass );
    }

    // drag from the object browser
    if ( pMime->hasFormat( "application/vnd.CBD.AWTreeWidgetObject" ) )
    {
        // unpack mime data
        QByteArray ba = pMime->data( "application/vnd.CBD.AWTreeWidgetObject" );
        AWTreeWidgetObject *pItem = nullptr;
        if ( ba.size() >= static_cast<qsizetype>(sizeof(pItem)) ) 
        {
            std::memcpy( &pItem, ba.constData(), sizeof(pItem) );
        }
        Q_ASSERT( pItem );

        AWObject *pObject = pItem->getObject();
        Q_ASSERT( pObject );

        return getClasses( false ).contains( pObject->metaObject()->className() );
    }

    // we can accept a png or svg from anywhere so we use standard mime types
    // but this is mostly for a drag from DStencilItemWidget
    if ( pMime->hasFormat( "image/png" ) && getClasses().contains( "DBitmap" ) ) return true;
    if ( pMime->hasFormat( "image/svg+xml" ) && getClasses().contains( "DVector" ) ) return true;

    return false;
}

void FRForm2::slotChangedSelection()
{
}


