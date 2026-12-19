#include "LibInfo.h"
#include "FRSpacer.h"

#include "FRSpacerWidget.h"

FRSpacer::FRSpacer( ADObject *pObjectParent, const QString &stringName )
    : DRectangleBase( pObjectParent, stringName )
{
    pen.setColor( Qt::magenta );
    nSizeType = SizeExpanding;
}

FRSpacer::~FRSpacer()
{
}

void FRSpacer::setSizeType( FRSpacer::SizeTypes n )
{
    nSizeType = n;
    emit signalChangedSizeType( nSizeType );
}

AWDataWidget *FRSpacer::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = AWObject::getObjectWidget( pWidgetParent );

    return p;
}

AWPropWidget *FRSpacer::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = AWObject::getPropWidget( pWidgetParent );

    pPropWidget->removeWidget( tr( "Layout" ) );

    pPropWidget->addWidget( tr("Layout"), new FRSpacerWidget( this, pPropWidget ) );

    return pPropWidget;
}

QDomElement FRSpacer::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = DRectangleBase::doSave( pdomDoc, pdomElemParent );

    domElemThis.setAttribute( "SizeType", (int)nSizeType );

    return domElemThis;
}

bool FRSpacer::doLoad( QDomElement *pdomElemObject )
{
    DRectangleBase::doLoad( pdomElemObject );

    nSizeType = (FRSpacer::SizeTypes)pdomElemObject->attribute( "SizeType", QString::number( (int)nSizeType ) ).toInt();

    return true;
}

void FRSpacer::slotSizeType( FRSpacer::SizeTypes n )
{
    if ( n == nSizeType ) return;
    setSizeType( n );
    setModified();
}

void FRSpacer::doHandleMove( DHandle *pHandle, const QPointF &pointScenePos )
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

void FRSpacer::doHandlesCreate()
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
            break;
        case SelectOnly:
            doInitSelect();
            break;
    }
}

void FRSpacer::doHandlesDelete()
{
    switch ( getSelectType() )
    {
        case SelectResize:
            doFiniResize();
            break;
        case SelectTransformRotate:
        case SelectTransformShear:
        case SelectMenu:
            break;
        case SelectOnly:
            doFiniSelect();
            break;
    }
}

void FRSpacer::doHandlesSync()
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
            break;
        case SelectOnly:
            doSyncSelect();
            break;
    }
}



