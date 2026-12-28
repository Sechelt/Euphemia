#include "LibInfo.h"
#include "FRForm.h"

#include <ADObjectSelectionManager.h>

#include <AWPanWidget.h>
#include <AWPalWidget.h>
#include <AWTreeWidget.h>

#include "FRFormEditorWidget.h"
#include "FRFormPalWidget.h"
#include "FRObject.h"
#include "FRCanvasObject.h"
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
#include "FRLayoutHorizontal.h"
#include "FRLayoutVertical.h"
#include "FRLayoutGrid.h"

FRForm::FRForm( ADObject *pParent, const QString &stringName )
    : AWObject( pParent, stringName )
{
    bCanCreateEditor = true; // is this being used?

    // meta for object factory (getObject())
    mapMeta.clear();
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
    mapMeta.insert( "FRLayoutHorizontal", ADMeta( QIcon(":D/LayoutHorizontal"), "FRLayoutHorizontal", "Layout Horizontal" ) );
    mapMeta.insert( "FRLayoutVertical", ADMeta( QIcon(":D/LayoutVertical"), "FRLayoutVertical", "Layout Vertical" ) );
    mapMeta.insert( "FRLayoutGrid", ADMeta( QIcon(":D/LayoutGrid"), "FRLayoutGrid", "Layout Grid" ) );
/*
    mapMeta.insert( "FRSpacerHorizontal", ADMeta( QIcon(":D/HSpacer"), "FRSpacerHorizontal", "Spacer Horizontal" ) );
    mapMeta.insert( "FRSpacerVertical", ADMeta( QIcon(":D/VSpacer"), "FRSpacerVertical", "Spacer Vertical" ) );
*/
    pSelectionManager = new ADObjectSelectionManager( this );
    connect( pSelectionManager, SIGNAL(signalChangedSelection()), SLOT(slotChangedSelection()) );
}

FRForm::~FRForm()
{
    if ( pSelectionManager )
    {
        pSelectionManager->doSelectNone();
        delete pSelectionManager; 
    }
}

void FRForm::setGeometry( const QRect &r )
{
    rectEditor = r;
    if ( isEditor() ) ((FRFormEditorWidget*)getEditorWidget())->setGeometryWin( rectEditor );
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
    else if ( stringClass == "FRLayoutHorizontal" )
    {
        p = new FRLayoutHorizontal( this );
    }
    else if ( stringClass == "FRLayoutVertical" )
    {
        p = new FRLayoutVertical( this );
    }
    else if ( stringClass == "FRLayoutGrid" )
    {
        p = new FRLayoutGrid( this );
    }
/*
    else if ( stringClass == "FRSpacerHorizontal" )
    {
        p = new FRSpacerHorizontal( pObjectParent );
    }
    else if ( stringClass == "FRSpacerVertical" )
    {
        p = new FRSpacerVertical( pObjectParent );
    }
*/
    if ( !p ) return nullptr;

    if ( p->inherits( "FRCanvasObject" ) && isEditor() )
    {
        FRFormEditorWidget *pEditor = (FRFormEditorWidget*)getEditorWidget();
        FRFormEditorCanvas *pCanvas = pEditor->getCanvas();
        ((FRCanvasObject*)p)->doCreateObject( pCanvas );
    }

    // announce the birth of a new child
    emit signalCreated( p );    
    emit signalCreated( this, p );

    return p;
}

QMenu *FRForm::getContextMenu( QWidget *pParent )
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

QDomElement FRForm::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )   
{                                                                                    
    QDomElement domElemThis = AWObject::doSave( pdomDoc, pdomElemParent );           

    // pos
    domElemThis.setAttribute( "x", rectEditor.left() );
    domElemThis.setAttribute( "y", rectEditor.top() );
    // size
    domElemThis.setAttribute( "Width", rectEditor.width() );
    domElemThis.setAttribute( "Height", rectEditor.height() );

    return domElemThis;                                                              
}                                                                                    
                                                                                     
bool FRForm::doLoad( QDomElement *pdomElemThis )                                   
{                                                                                    
   AWObject::doLoad( pdomElemThis );                                                

   // pos
   rectEditor.setLeft( pdomElemThis->attribute( "x", "10" ).toInt() ); 
   rectEditor.setTop( pdomElemThis->attribute( "y", "10" ).toInt() );
   // size
   rectEditor.setWidth( pdomElemThis->attribute( "Width", "100" ).toInt() );
   rectEditor.setHeight( pdomElemThis->attribute( "Height", "100" ).toInt() );

   return true;                                                                     
}                                                                                    

bool FRForm::doMousePress( QMouseEvent *pEvent )
{
    // we only care about the left mouse button
    if ( pEvent->button() != Qt::LeftButton ) return false;
    nButton = Qt::LeftButton;

    Q_ASSERT( nState == StateWaiting );
    Q_ASSERT( !pObject );
    Q_ASSERT( pointPress.isNull() );

    pointIndicator = QPoint();
    pointMouse = pointPress = pEvent->pos();
    pTarget = getTarget( this );
    if ( pTarget ) pointIndicator = pTarget->getDropPoint( pointMouse );

    // on a handle?
    {
        FRFormEditorWidget *pEditor = (FRFormEditorWidget*)pEditorWidget;
        FRFormEditorOverlay *pOverlay = pEditor->getOverlay();

        QList<ADObject*> l = getSelectionManager()->getSelected();
        for ( ADObject *p : l )
        {
            if ( p->inherits( "FRCanvasObject" ) )
            {
                FRCanvasObject *pObject = (FRCanvasObject*)p;
                FRLayout *pLayout = pObject->getLayout();
                QRect rect = pObject->getGeometry();
                // coords are in parent widget when in a layout so adjust to editor/canvas
                if ( pLayout )
                {
                    QLayout *p2 = (QLayout*)pLayout->getObject();
                    rect.moveTopLeft( rect.topLeft() + p2->parentWidget()->geometry().topLeft() );
                }
                // no sizers when in a layout 
                if ( !pLayout )
                {
                    if ( pOverlay->getRect( rect.topLeft(), FRFormEditorOverlay::HandleTypeTopLeft ).contains( pointPress ) )
                    {
                        this->pObject = pObject;
                        nState = StatePressHandleTopLeft;
                        return true;
                    }
                    else if ( pOverlay->getRect( rect.bottomRight(), FRFormEditorOverlay::HandleTypeBottomRight ).contains( pointPress ) )
                    {
                        this->pObject = pObject;
                        nState = StatePressHandleBottomRight;
                        return true;
                    }
                }
                // we always have a move when selected
                if ( pOverlay->getRect( rect.center(), FRFormEditorOverlay::HandleTypeMove ).contains( pointPress ) )
                {
                    this->pObject = pObject;
                    if ( pObject == pTarget )
                    {
                        pTarget = nullptr;
                        pointIndicator = QPoint();
                    }
                    nState = StatePressHandleMove;
                    return true;
                }
            }
        }
    }

    // on a selected object?
    // we pri a selected object even when behind an unselected object
    {
        QList<ADObject*> l = getSelectionManager()->getSelected();
        for ( ADObject *p : l )
        {
            if ( p->inherits( "FRCanvasObject" ) )
            {
                FRCanvasObject *pObject = (FRCanvasObject*)p;
                if ( pObject->getGeometry().contains( pointPress ) )
                {
                    // cycle selection at point
                    // do nothing - for now
                    // move and release will do nothing
                    this->pObject = pObject;
                    if ( pObject == pTarget )
                    {
                        pTarget = nullptr;
                        pointIndicator = QPoint();
                    }
                    nState = StatePressObject;
                    return true;
                }
            }
        }
    }

    // on an unselected object?
    {
        QList<ADObject*> l = getObjects( QString(), QString(), "FRCanvasObject" );
        for ( ADObject *p : l )
        {
            FRCanvasObject *pObject = (FRCanvasObject*)p;
            if ( pObject->getGeometry().contains( pointPress ) )
            {
                this->pObject = pObject;
                if ( pObject == pTarget )
                {
                    pTarget = nullptr;
                    pointIndicator = QPoint();
                }
                nState = StatePressObject;
                return true;
            }
        }
    }

    // select none
    slotSelectNone();

    return false;
}

bool FRForm::doMouseMove( QMouseEvent *pEvent )
{
    if ( nButton != Qt::LeftButton ) return false;

    pointMouse = pEvent->pos();
    if ( pTarget ) pointIndicator = pTarget->getDropPoint( pointMouse );
    FRFormEditorWidget *pEditor = (FRFormEditorWidget*)pEditorWidget;
    FRFormEditorOverlay *pOverlay = pEditor->getOverlay();

    switch ( nState )
    {
        case StateWaiting:
        case StatePressObject:
            return false;
        case StatePressHandleTopLeft:
            nState = StateMoveHandleTopLeft;
            [[fallthrough]];
        case StateMoveHandleTopLeft:
            {
                QRect r = pObject->getGeometry();
                r.setTopLeft( pointMouse );
                pObject->slotGeometry( r );
                pOverlay->update();
            }
            return true;
        case StatePressHandleBottomRight:
            nState = StateMoveHandleBottomRight;
            [[fallthrough]];
        case StateMoveHandleBottomRight:
            {
                QRect r = pObject->getGeometry();
                r.setBottomRight( pointMouse );
                pObject->slotGeometry( r );
                pOverlay->update();
            }
            return true;
        case StatePressHandleMove:
            {
                nState = StateMoveHandleMove;
                // is it in a layout?
                FRLayout *pLayout = pObject->getLayout();
                if ( pLayout )
                {
                    pLayout->doTake( pObject );
/*
                    FRFormEditorWidget *pEditor = (FRFormEditorWidget*)getEditorWidget();
                    FRFormEditorCanvas *pCanvas = pEditor->getCanvas();

                    // remove from layout
                    if ( pObject->inherits( "FRWidget" ) )
                    {
                        QWidget *pWidget = (QWidget*)pObject->getObject();
                        pLayout->removeWidget( pWidget );
                        pWidget->setParent( pCanvas );
                        pWidget->setVisible( true );
                    }
                    else if ( pObject->inherits( "FRLayout" ) )
                    {
                        QLayout *pLayoutParent = (QLayout*)pLayout->parent();
                        pLayoutParent->removeItem( pLayout );
                        pLayout->setParent( nullptr );
                        Q_ASSERT( !pLayout ); // needs work here
                    }
                    else
                    {
                        printf( "[PAH][%s][%s][%d] Unhandled class.\n", __FILE__, __FUNCTION__, __LINE__ );
                    }
*/
                }
            }
            [[fallthrough]];
        case StateMoveHandleMove:
            {
                QRect r = pObject->getGeometry();
                r.moveCenter( pointMouse );
                pObject->slotGeometry( r );
                pOverlay->update();
            }
            return true;
    }
    return false;
}

bool FRForm::doMouseRelease( QMouseEvent *pEvent )
{
    Q_UNUSED( pEvent );

    if ( nButton != Qt::LeftButton ) return false;

    bool bReturn = false;

    switch ( nState )
    {
        case StateWaiting:
            break;
        case StatePressObject:
            if ( pObject->isSelected() )
            {
                doCycleSelection();
            }
            else
            {
                slotSelectNone();
                getSelectionManager()->setSelected( pObject );
            }
            break;
        case StatePressHandleTopLeft:
            bReturn = true;
            break;
        case StateMoveHandleTopLeft:
            bReturn = true;
            break;
        case StatePressHandleBottomRight:
            bReturn = true;
            break;
        case StateMoveHandleBottomRight:
            bReturn = true;
            break;
        case StatePressHandleMove:
            bReturn = true;
            break;
        case StateMoveHandleMove:
            if ( pTarget && !pointIndicator.isNull() )
            {
                if ( pTarget->doDrop( pObject, pointIndicator ) )
                {
// failed to get layout to recalc last item added so User must jiggle it - event optimized out? - pain

// QRect r = pTarget->getGeometry();
// r.setBottomRight( r.bottomRight() + QPoint( 5, 5 ) );
// pTarget->setGeometry( r );

// QWidget *pWidget = (QWidget*)pObject->getObject();
// QLayout *pLayout = (QLayout*)pTarget->getObject();

// QResizeEvent event( pLayout->parentWidget()->size(), QSize());
// QCoreApplication::sendEvent( pLayout->parentWidget(), &event);    

// pLayout->parentWidget()->updateGeometry();
// pLayout->invalidate();
// pLayout->activate();

// pLayout->update();
// pLayout->setGeometry( pLayout->geometry() );
// pTarget->setGeometry( pTarget->getGeometry() );
                    slotChangedSelection();
                }
            }
            bReturn = true;
            break;
    }

    nButton = Qt::NoButton;
    pObject = nullptr;
    pointIndicator = pointMouse = pointPress = QPoint();
    pTarget = nullptr;
    nState = StateWaiting;
    return bReturn;
}

bool FRForm::doDragEnter( QDragEnterEvent *pEvent )
{
    const QMimeData *pMime = pEvent->mimeData();
    pointMouse = pEvent->position().toPoint();

    if ( canDrop( pMime, pointMouse ) )
    {
        slotSelectNone();

        // indicate drop target 
        pTarget = getTarget( this );
        if ( pTarget ) pointIndicator = pTarget->getDropPoint( pointMouse );
        slotChangedSelection();
        return true;
    }
    return false;
}

bool FRForm::doDragMove( QDragMoveEvent *pEvent )
{
    // NOTE: We only get here if we accepted in doDragEnter.

    const QMimeData *pMime = pEvent->mimeData();
    pointMouse = pEvent->position().toPoint();

    // turn off any indication of drop target
    pointIndicator = QPoint();

    if ( !canDrop( pMime, pointMouse ) ) 
    {
        pointIndicator = QPoint();
        slotChangedSelection();
        return false;
    }

    // indicate drop target 
    if ( pTarget ) pointIndicator = pTarget->getDropPoint( pointMouse );
    slotChangedSelection();

    return true;
}

bool FRForm::doDrop( QDropEvent *pEvent )
{
    const QMimeData *pMime = pEvent->mimeData();
    pointMouse = pEvent->position().toPoint();

    // turn off any indication of drop target
    pointIndicator = QPoint();

    // validate
    if ( !canDrop( pMime, pointMouse ) ) 
    {
        pointIndicator = pointMouse = QPoint();
        pTarget = nullptr;
        slotChangedSelection();
        return false;
    }

    if ( pTarget ) pointIndicator = pTarget->getDropPoint( pointMouse );
    slotChangedSelection();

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
        pointIndicator = pointMouse = QPoint();
        pTarget = nullptr;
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
        pointIndicator = pointMouse = QPoint();
        pTarget = nullptr;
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
    if ( !p ) 
    {
        pointIndicator = pointMouse = QPoint();
        pTarget = nullptr;
        return false;
    }

    if ( p->inherits( "FRCanvasObject" ) )
    {
        FRCanvasObject *pObjectCanvas = (FRCanvasObject*)p;
        QRect r = pObjectCanvas->getGeometry();
        r.moveTopLeft( pointMouse );
        pObjectCanvas->slotGeometry( r );
        pObjectCanvas->setVisible( true );
        // are dropping into a layout?
        if ( pTarget && !pointIndicator.isNull() )
        {
            pTarget->doDrop( pObjectCanvas, pointIndicator );
        }
    }
    getSelectionManager()->setSelected( p, true );

    pointIndicator = pointMouse = QPoint();
    pTarget = nullptr;
    slotChangedSelection();

    return true;
}

bool FRForm::doDragLeave( QDragLeaveEvent *pEvent )
{
    Q_UNUSED( pEvent );
    pointMouse = QPoint();
    pTarget = nullptr;
    slotChangedSelection();
    return true;
}

void FRForm::doPaintOverlay( FRFormEditorOverlay *pOverlay, QPainter *pPainter )
{
    // paint target
    // - we always paint the target - even if not selected
    // - if target is also selected - it will get selection painted over (with handles) below
    {
        FRLayout *pTargetPaint = pTarget;                               // this is set if we are dragging/moving
        if ( !pTargetPaint ) pTargetPaint = getTarget( this );          // we still may have a target
        if ( pTargetPaint == pObject ) pTargetPaint = nullptr;          // adjusting size of target 
        if ( pTargetPaint ) doPaintOverlayTarget( pOverlay, pPainter, pTargetPaint );
    }
                    
    pPainter->save();

    QPen pen( Qt::magenta );
    pPainter->setPen( pen );
                
    // selection can be selected objects from anywhere in the hierarchy of the form
    QList<ADObject*> l = getSelectionManager()->getSelected();
    for ( ADObject *p : l )
    {
        // selected widget or layout (including any nested and selected layout)
        if ( p->inherits( "FRCanvasObject" ) )
        {
            FRCanvasObject *    pObject = (FRCanvasObject*)p;
            FRLayout *          pLayout = pObject->getLayout();  
            QRect               rect;
            // object is in a layout?
            if ( pLayout )
            {
                // convert coords to canvas
                QLayout *p2 = (QLayout*)pLayout->getObject();
                rect = pObject->getGeometry();
                rect.moveTopLeft( rect.topLeft() + p2->parentWidget()->geometry().topLeft() );
            }
            else
            {
                // in editor coords
                rect = pObject->getGeometry();
            }
            pOverlay->doPaintIndicator( pPainter, rect, FRFormEditorOverlay::IndicatorTypeRect );
            if ( !pObject->isManaged() )
            {
                pOverlay->doPaintHandle( pPainter, rect.topLeft(), FRFormEditorOverlay::HandleTypeTopLeft );
                pOverlay->doPaintHandle( pPainter, rect.bottomRight(), FRFormEditorOverlay::HandleTypeBottomRight );
            }
            if ( !pObject->isRoot() )
                pOverlay->doPaintHandle( pPainter, rect.center(), FRFormEditorOverlay::HandleTypeMove );
        }
    }

    pPainter->restore();
}

// the layout geometry is relative to a background widget so we use an offset
void FRForm::doPaintOverlayTarget( FRFormEditorOverlay *pOverlay, QPainter *pPainter, FRLayout *p )
{
    Q_ASSERT( p );
    QLayout *pLayout = (QLayout*)p->getObject();
    Q_ASSERT( pLayout );
    QWidget *pWidget = pLayout->parentWidget();             // all layout coords (even nested layouts) are relative to the same widget
    Q_ASSERT( pWidget );
    QPoint pointOffset = pWidget->geometry().topLeft(); 
    QRect r;

    pPainter->save();

    // entire target/layout (in case we have no items or items do not fill entire layout)
    pOverlay->doPaintIndicator( pPainter, pWidget->geometry(), FRFormEditorOverlay::IndicatorTypeLayoutTarget );

    // do items
    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        if ( pItem->spacerItem() ) 
        {
            r = pItem->geometry();
            r.moveTopLeft( r.topLeft() + pointOffset );
            pPainter->setPen( QPen( Qt::green, 1, Qt::DotLine ) );
            pPainter->drawRect( r );
        } 
        else 
        {
            // layout or widget
            r = pItem->geometry();
            r.moveTopLeft( r.topLeft() + pointOffset );
            pPainter->setPen( QPen( Qt::red, 1, Qt::SolidLine ) );
            pPainter->drawRect( r );
        }
    }

    // target pos
    if ( !pointIndicator.isNull() ) 
        pOverlay->doPaintIndicator( pPainter, QRect( pointIndicator, pointIndicator ), FRFormEditorOverlay::IndicatorTypeLayoutTargetPos );

    pPainter->restore();
}

bool FRForm::slotOpenEditor()
{
    if ( pEditorWidget ) return true;

    // create view
    FRFormEditorWidget *pEditor;
    pEditorWidget = pEditor = new FRFormEditorWidget( this, getEditorWidgetParent() );

    // load the view
    // top level children works for all but nested layouts so FRLayout::doCreateObject() should do their children

    // do all widgets first
    {
        QList<ADObject*> listChildren = getObjects( QString(), QString(), "FRWidget" );                                            
        for ( ADObject *pChild : listChildren )
        {
            ((FRCanvasObject*)pChild)->doCreateObject( pEditor->getCanvas() );
        }                           
    }

    // now do layouts
    {
        QList<ADObject*> listChildren = getObjects( QString(), QString(), "FRLayout" );                                            
        for ( ADObject *pChild : listChildren )
        {
            ((FRCanvasObject*)pChild)->doCreateObject( pEditor->getCanvas() );
        }                           
    }

    // let world know we have created the editor so any prep can happen
    emit signalEditorOpened( pEditorWidget );       // for those that connected directly to this
    emit signalEditorOpened( this, pEditorWidget ); // echo up

    return true;
}

bool FRForm::slotCloseEditor()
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
        if ( pChild->inherits( "FRCanvasObject" ) )
        {
            ((FRCanvasObject*)pChild)->doDeleteObject();                                                                                                                                  
        }
    }                           
                                                                                                           
    // delete the editor
    delete pEditorWidget;
    pEditorWidget = nullptr;

    return true;
}

void FRForm::slotSelectAll()
{
    getSelectionManager()->doSelectAll();
}

void FRForm::slotSelectNone()
{
    getSelectionManager()->doSelectNone();
}

void FRForm::slotGeometry( const QRect &r )
{
    if ( r == getGeometry() ) return;
    setGeometry( r );
    setModified();
}

// pass FRForm to get it started
// it could have other than FRLayout but its all FRLayout after that
FRLayout *FRForm::getTarget( ADObject *p )
{
    // is it us?
    if ( p->inherits( "FRLayout" ) )
    {
        FRLayout *pLayout = (FRLayout*)p;
        if ( pLayout->isTarget() ) return pLayout;
    }

    // dive deeper
    QList<ADObject *> l = p->getObjects( QString(), QString(), "FRLayout" );
    for ( ADObject *pObject : l )
    {
        FRLayout *pLayoutTarget = getTarget( pObject );
        if ( pLayoutTarget ) return pLayoutTarget;
    }
    return nullptr;
}

void FRForm::doCycleSelection()
{
printf( "[PAH][%s][%s][%d] TODO\n", __FILE__, __FUNCTION__, __LINE__ );
return;
    Q_ASSERT( pObject );

    /*
        if pobject has layout then layout selected
        else if object behind pobject select object
        else if object on top of pobject select object
    */
/*
    // layout based
    if ( pObject->inLayout() )
    {
        getSelectionManager()->setSelectNone();
        FRObject *pObjectLayout = getObject( pObject->getLayout() );
        Q_ASSERT( pObjectFront );
        pObject = (FRCanvasObject*)pObjectFront;
        getSelectionManager()->setSelected( pObject );
        return;
    }

    // z-order based
    QWidget *p;
    if ( pObject->inherits( "FRLayout" ) )
    {
        QLayout *pLayout = (QLayout*)pObject->getObject();
        p = pLayout->parentWidget();
    }

    if ( pObject->inherits( "FRWidget" ) )
    {
        p = (QWidget*)pObject->getObject();
    }

    // object behind? (ignores layouts that may be behind) 
    {
        bool bTransparent = p->testAttribute( Qt::WA_TransparentForMouseEvents );

        // Make the front widget invisible to hit-testing
        p->setAttribute( Qt::WA_TransparentForMouseEvents, true );

        // Find the widget at the global screen position
        QWidget *pWidgetBehind = QApplication::widgetAt( p->mapToGlobal( p->rect()->center() ) );

        // Restore original state
        p->setAttribute( Qt::WA_TransparentForMouseEvents, bTransparent );

        if ( pWidgetBehind )
        {
            getSelectionManager()->setSelectNone();
            getSelectionManager()->setSelected( pObject->getLayout() );
            pObject = pObject->getLayout();
            return;
        }
    }

    // object in front?
    {
        QWidget *pWidgetFront = QApplication::widgetAt( p->mapToGlobal( p->rect()->center() ) );
        if ( pWidgetFront )
        {
            getSelectionManager()->setSelectNone();
            FRObject *pObjectFront = getObject( pWidgetFront );
            Q_ASSERT( pObjectFront );
            pObject = (FRCanvasObject*)pObjectFront;
            getSelectionManager()->setSelected( pObject );
            return;
        }
    }
*/
}

bool FRForm::canDrop( const QMimeData *pMime, const QPoint &point )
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

bool FRForm::isLayout( const QString &stringClass )
{
    QString s = getClass( stringClass ); // make sure we are NOT dealing with a friendly name
    if ( s == "FRLayoutHorizontal" ) return true;
    if ( s == "FRLayoutVertical" ) return true;
    if ( s == "FRLayoutGrid" ) return true;
    return false;
}

void FRForm::slotChangedSelection()
{
    if ( !isEditor() ) return;
    FRFormEditorWidget *pEditor = (FRFormEditorWidget *)pEditorWidget;
    FRFormEditorOverlay *pOverlay = pEditor->getOverlay();
    pOverlay->update();
}


