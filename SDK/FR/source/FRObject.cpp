#include "LibInfo.h"
#include "FRObject.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

//
FRObject::FRObject( FRForm *pForm, const QString &stringName )
    : AWObject( pForm, stringName )
{
    this->pForm = pForm;
    bSelectable = true;
}

FRObject::~FRObject()
{
}

AWDataWidget *FRObject::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = AWObject::getObjectWidget( pWidgetParent );
    return p;
}

AWPropWidget *FRObject::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = AWObject::getPropWidget( pWidgetParent );
    return pPropWidget;
}

ADObjectSelectionManager *FRObject::getSelectionManager()
{ 
    return pForm->getSelectionManager(); 
}

//
FRCanvas::FRCanvas( FRForm *pForm, const QString &stringName )
    : FRObject( pForm, stringName )
{
    r = QRect( 0, 0, 32, 32 ); // value better than none
}

FRCanvas::~FRCanvas()
{
    if ( pObject )
    {
        delete pObject;
        pObject = nullptr;
    }
}

AWDataWidget *FRCanvas::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = FRObject::getObjectWidget( pWidgetParent );
    return p;
}

AWPropWidget *FRCanvas::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRObject::getPropWidget( pWidgetParent );
    return pPropWidget;
}

QDomElement FRCanvas::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )   
{                                                                                    
    QDomElement domElemThis = AWObject::doSave( pdomDoc, pdomElemParent );           

    // pos
    domElemThis.setAttribute( "x", r.left() );
    domElemThis.setAttribute( "y", r.top() );
    // size
    domElemThis.setAttribute( "Width", r.width() );
    domElemThis.setAttribute( "Height", r.height() );

    return domElemThis;                                                              
}                                                                                    
                                                                                     
bool FRCanvas::doLoad( QDomElement *pdomElemThis )                                   
{                                                                                    
   AWObject::doLoad( pdomElemThis );                                                

   // pos
   r.setLeft( pdomElemThis->attribute( "x", "10" ).toInt() ); 
   r.setTop( pdomElemThis->attribute( "y", "10" ).toInt() );
   // size
   r.setWidth( pdomElemThis->attribute( "Width", "100" ).toInt() );
   r.setHeight( pdomElemThis->attribute( "Height", "100" ).toInt() );

   return true;                                                                     
}                                                                                    

void FRCanvas::doDeleteObject()
{
    delete pObject;
    pObject = nullptr;
}

//
FRWidget::FRWidget( FRForm *pForm, const QString &stringName )
    : FRCanvas( pForm, stringName )
{
}

FRWidget::~FRWidget()
{
}

void FRWidget::setVisible( bool b )
{
   if ( !pObject ) return;
   ((QWidget *)pObject)->setVisible( b );
}

void FRWidget::setGeometry( const QRect &rect )
{
   r = rect;
   if ( pObject )
   {
       QWidget *pWidget = (QWidget*)pObject;
       pWidget->setGeometry( r );
   }
   emit signalChangedGeometry( r );
}

void FRWidget::setSizePolicy( const QSizePolicy &t )
{
    sizePolicy = t;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setSizePolicy( sizePolicy );
    }
    emit signalChangedSizePolicy( sizePolicy );
}

void FRWidget::setSizeConstraints( const QSize &sizeMin, const QSize &sizeMax )
{
    sizeMinimum = sizeMin;
    sizeMaximum = sizeMax;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setMinimumSize( sizeMin );
        pWidget->setMaximumSize( sizeMax );
    }
    emit signalChangedSizeConstraints( sizeMinimum, sizeMaximum );
}

void FRWidget::setSizeIncrement( const QSize &size )
{
    sizeIncrement = size;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setSizeIncrement( sizeIncrement );
    }
    emit signalChangedSizeIncrement( sizeIncrement );
}

void FRWidget::setMargins( const QMargins &m )
{
    margins = m;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setContentsMargins( margins );
    }
    emit signalChangedMargins( margins );
}

QDomElement FRWidget::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = FRCanvas::doSave( pdomDoc, pdomElemParent );

    domElemThis.setAttribute( "SizeConstraintsNull", bSizeConstraintsNull );

    if ( !bSizeConstraintsNull )
    {
        // size policy
        domElemThis.setAttribute( "SizePolicy.x", sizePolicy.horizontalPolicy() );
        domElemThis.setAttribute( "SizePolicy.y", sizePolicy.verticalPolicy() );
        // size constraints
        domElemThis.setAttribute( "Min.x", sizeMinimum.width() );
        domElemThis.setAttribute( "Min.y", sizeMinimum.height() );
        domElemThis.setAttribute( "Max.x", sizeMaximum.width() );
        domElemThis.setAttribute( "Max.y", sizeMaximum.height() );
        // size increment
        domElemThis.setAttribute( "Inc.x", sizeIncrement.width() );
        domElemThis.setAttribute( "Inc.y", sizeIncrement.height() );
        // margins
        domElemThis.setAttribute( "Margin.N", margins.top() );
        domElemThis.setAttribute( "Margin.S", margins.bottom() );
        domElemThis.setAttribute( "Margin.W", margins.left() );
        domElemThis.setAttribute( "Margin.E", margins.right() );
    }

    return domElemThis;
}

bool FRWidget::doLoad( QDomElement *pdomElemThis )
{
    FRCanvas::doLoad( pdomElemThis );

    QString stringAttribute;

    bSizeConstraintsNull = pdomElemThis->attribute( "SizeConstraintsNull", "1" ).toInt();

    if ( !bSizeConstraintsNull )
    {
        // size policy
        sizePolicy.setHorizontalPolicy( (QSizePolicy::Policy)(pdomElemThis->attribute( "SizePolicy.x", "0" ).toInt()) );
        sizePolicy.setVerticalPolicy( (QSizePolicy::Policy)(pdomElemThis->attribute( "SizePolicy.y", "0" ).toInt()) );
        // size constraints
        sizeMinimum.setWidth( pdomElemThis->attribute( "Min.x", "0" ).toInt() );
        sizeMinimum.setHeight( pdomElemThis->attribute( "Min.y", "0" ).toInt() );
        sizeMaximum.setWidth( pdomElemThis->attribute( "Max.x", "0" ).toInt() );
        sizeMaximum.setHeight( pdomElemThis->attribute( "Max.y", "0" ).toInt() );
        // size increment
        sizeIncrement.setWidth( pdomElemThis->attribute( "Inc.x", "0" ).toInt() );
        sizeIncrement.setHeight( pdomElemThis->attribute( "Inc.y", "0" ).toInt() );
        // margins
        margins.setTop( pdomElemThis->attribute( "Margin.N", "0" ).toInt() );
        margins.setBottom( pdomElemThis->attribute( "Margin.S", "0" ).toInt() );
        margins.setLeft( pdomElemThis->attribute( "Margin.W", "0" ).toInt() );
        margins.setRight( pdomElemThis->attribute( "Margin.E", "0" ).toInt() );
    }

    return true;
}

void FRWidget::slotGeometry( const QRect &rect )
{
    if ( rect == getGeometry() ) return;
    setGeometry( rect );
    setModified();
}

void FRWidget::slotSizePolicy( const QSizePolicy &t )
{
    if ( t == sizePolicy ) return;
    setSizePolicy( t );
    setModified();
}

void FRWidget::slotSizeConstraints( const QSize &sizeMin, const QSize &sizeMax )
{
    if ( sizeMin == sizeMinimum && sizeMax == sizeMaximum ) return;
    setSizeConstraints( sizeMin, sizeMax );
    setModified();
}

void FRWidget::slotSizeIncrement( const QSize &size )
{
    if ( size == sizeIncrement ) return;
    setSizeIncrement( size );
    setModified();
}

void FRWidget::slotMargins( const QMargins &m )
{
    if ( m == margins ) return;
    setMargins( m );
    setModified();
}

void FRWidget::doPostCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( pObject );
    QWidget *pWidget = (QWidget*)pObject;

    pWidget->setGeometry( getGeometry() );

    if ( bSizeConstraintsNull )
    {
        // adopt size constraint defaults from widget
        sizePolicy      = pWidget->sizePolicy();
        sizeMinimum     = pWidget->minimumSize();
        sizeMaximum     = pWidget->maximumSize();
        sizeIncrement   = pWidget->sizeIncrement();
        bSizeConstraintsNull = false;
    }
    else
    {
        // set size constraints
        pWidget->setSizePolicy( sizePolicy );
        pWidget->setMinimumSize( sizeMinimum );
        pWidget->setMaximumSize( sizeMaximum );
        pWidget->setSizeIncrement( sizeIncrement );
    }

    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
    pWidget->installEventFilter( this );
}

bool FRWidget::eventFilter( QObject *p, QEvent *pEvent )
{
    if ( p != pObject ) return FRCanvas::eventFilter( p, pEvent );

    QWidget *pWidget = qobject_cast<QWidget *>( p );

    if ( pEvent->type() == QEvent::Move )
    {
        bool bReturn = FRCanvas::eventFilter( p, pEvent );
        slotGeometry( pWidget->geometry() );
        return bReturn;
    } 
    else if ( pEvent->type() == QEvent::Resize ) 
    {
        bool bReturn = FRCanvas::eventFilter( p, pEvent );
        slotGeometry( pWidget->geometry() );
        return bReturn;
    }

    return FRCanvas::eventFilter( p, pEvent );
}


