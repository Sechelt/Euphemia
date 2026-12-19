#include "LibInfo.h"
#include "FRLayout.h"

#include <WGeometryWidget.h>
#include <WLayoutWidget.h>

#include "DDiagram.h"
#include "DGraphicsProxyItem.h"

FRLayout::FRLayout( ADObject *pObjectParent, const QString &stringName )
    : DRectangleBase( pObjectParent, stringName )
{
    //
    pen.setColor( Qt::magenta );
    pHandleInsert = nullptr;

    // we want to know when a child object is deleted or reparented (simpler than overriding methods with the signals)
    connect( this, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotDeleted(ADObject*)) );
    connect( this, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildRemoved(ADObject*)) );
}

FRLayout::~FRLayout()
{
}

void FRLayout::setPos( const QPointF &point )
{
    // do self
    DRectangleBase::setPos( point );
    // do content
    doGroupSync();
}

void FRLayout::setSize( const QSizeF &size )
{
    // do self
    DRectangleBase::setSize( size );
    // do content
    doLayout();
}

void FRLayout::setSelected( bool b )
{
   if ( b == isSelected() ) return;

   DRectangleBase::setSelected( b );

   // we must redraw self to hide/show outline
   getProxy()->update();
}

AWDataWidget *FRLayout::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = AWObject::getObjectWidget( pWidgetParent );

    return p;
}

AWPropWidget *FRLayout::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = AWObject::getPropWidget( pWidgetParent );

    // geometry
    {
        WGeometryWidget *p = new WGeometryWidget( getPos(), getSize(), pPropWidget );
        // pos
        connect( p, SIGNAL(signalChangedPos(const QPointF &)), this, SLOT(slotPos(const QPointF &)) );
        connect( this, SIGNAL(signalChangedPos(const QPointF &)), p, SLOT(slotPos(const QPointF &)) );
        // size
        connect( p, SIGNAL(signalChangedSize(const QSizeF &)), this, SLOT(slotSize(const QSizeF &)) );
        connect( this, SIGNAL(signalChangedSize(const QSizeF &)), p, SLOT(slotSize(const QSizeF &)) );

        pPropWidget->addWidget( tr("Geometry"), p );
    }
    // layout
    {
        WLayoutWidget *p = new WLayoutWidget( pPropWidget );
        // size hint
        p->setSizeHint( getSizeHint() );
        connect( p, SIGNAL(signalChangedSizeHint(const QSizeF &)), this, SLOT(slotSizeHint(const QSizeF &)) );
        connect( this, SIGNAL(signalChangedSizeHint(const QSizeF &)), p, SLOT(slotSizeHint(const QSizeF &)) );
        // margins
        p->setMargins( margins );
        connect( p, SIGNAL(signalChangedMargins(const QMargins &)), this, SLOT(slotMargins(const QMargins &)) );
        connect( this, SIGNAL(signalChangedMargins(const QMargins &)), p, SLOT(slotMargins(const QMargins &)) );
        // constraints
        p->setSizeConstraints( getSizeMinimum(), getSizeMaximum() );
        connect( p, SIGNAL(signalChangedSizeConstraints(const QSizeF &,const QSizeF &)), this, SLOT(slotSizeConstraints(const QSizeF &,const QSizeF &)) );
        connect( this, SIGNAL(signalChangedSizeConstraints(const QSizeF &,const QSizeF &)), p, SLOT(slotSizeConstraints(const QSizeF &,const QSizeF &)) );
        // stretch
        p->setStretch( getStretch() );
        connect( p, SIGNAL(signalChangedStretch(const QSizeF &)), this, SLOT(slotStretch(const QSizeF &)) );
        connect( this, SIGNAL(signalChangedStretch(const QSizeF &)), p, SLOT(slotStretch(const QSizeF &)) );

        pPropWidget->addWidget( tr("Layout"), p );
    }

    return pPropWidget;
}

void FRLayout::doGroupSync()
{
    QObjectList l = children();
    QObject *p;

    foreach ( p, l )                                        
    {
        if ( !p->inherits( "DObject" ) ) continue; 
        DObject *pObject = (DObject*)p;
        pObject->doGroupSync();
    }
}

/*!
 * \brief Prevent sizeHint from being changed by a controller. 
 *  
 * The size hint is calculated, based upon the objects being managed, and cached in sizeHint.
 * 
 * \author pharvey (9/21/20)
 * 
 * \param size 
 */
void FRLayout::slotSizeHint( const QSizeF &size )
{
    if ( !children().count() ) return DRectangleBase::slotSizeHint( size );

    doMessage( "ERROR", tr("Size hint is currently controlled/calculated by a layout.") );

    // let controller know request failed
    emit signalChangedSizeHint( sizeHint );
}

/*!
 * \brief Prevent size constraints from being changed by a controller. 
 *  
 * Size constraints are calculated, based upon the objects being managed, and cached in sizeMinimum and sizeMaximum.
 * 
 * \author pharvey (9/21/20)
 * 
 * \param size 
 */
void FRLayout::slotSizeConstraints( const QSizeF &sizeMin, const QSizeF &sizeMax )
{
    if ( !children().count() ) return DRectangleBase::slotSizeConstraints( sizeMin, sizeMax );

    doMessage( "ERROR", tr("Size constraint is currently controlled/calculated by a layout.") );

    // let controller know request failed
    emit signalChangedSizeConstraints( sizeMinimum, sizeMaximum );
}

/*!
 * \brief Captures when a child (a DObject we are managing) gets deleted.
 *   
 * Derived classes will want to do some house keeping.
 *  
 * Triggered by this::signalDeleted().
 *  
 * \author pharvey (9/9/20)
 */
void FRLayout::slotDeleted( ADObject *p )
{
    // default is same as child removed
    slotChildRemoved( p );
}

/*!
 * \brief Captures when a child (a DObject we are managing) gets reparented.
 *  
 * Derived classes will want to do some house keeping.
 *  
 * Triggered by this::signalChildRemoved().
 *  
 * \author pharvey (9/9/20)
 */
void FRLayout::slotChildRemoved( ADObject * )
{
    // derived classes will; remove from our content and update layout
}

void FRLayout::slotChangedContent()
{
    doInitLayout();
    doLayout();
    emit signalChangedLayout();
}

void FRLayout::doHandleMove( DHandle *pHandle, const QPointF &pointScenePos )
{
    switch ( getSelectType() )
    {
        case SelectResize:
            doResize( pHandle, pointScenePos );
            break;
        case SelectTransformRotate:
        case SelectTransformShear:
        case SelectMenu:
        case SelectOnly:
            break;
    }
}

void FRLayout::doHandlesCreate()
{
    Q_ASSERT( vectorHandles.count() == 0 );

    switch ( getSelectType() )
    {
        case SelectResize:
            doInitResize();
            break;
        case SelectTransformRotate:
        case SelectTransformShear:
        case SelectMenu:
        case SelectOnly:
            break;
    }
}

void FRLayout::doHandlesDelete()
{
    switch ( getSelectType() )
    {
        case SelectResize:
            doFiniResize();
            break;
        case SelectTransformRotate:
        case SelectTransformShear:
        case SelectMenu:
        case SelectOnly:
            break;
    }
}

void FRLayout::doHandlesSync()
{
    Q_ASSERT( vectorHandles.count() > 0 );

    switch ( getSelectType() )
    {
        case SelectResize:
            doSyncResize();
            break;
        case SelectTransformRotate:
        case SelectTransformShear:
        case SelectMenu:
        case SelectOnly:
            break;
    }
}

/*!
 * \brief Create resize handles. 
 *  
 * We let DRectangleBase create the standard 4 handles but then change the function of 
 * the top-left handle to FunctionMove. We do this because a layout can get completely 
 * covered by the objects it manages. This means we can not move it in the usual way. 
 * 
 * \author pharvey (9/19/20)
 */
void FRLayout::doInitResize()
{
    DRectangleBase::doInitResize();
    vectorHandles[CBD::RectangleTopLeft]->setFunction( DHandle::FunctionMove );
}


