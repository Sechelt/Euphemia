#include "LibInfo.h"
#include "FRPushButton.h"

#include <FRGraphicsProxyObject.h>

#include "FRForm.h"

FRPushButton::FRPushButton( FRForm *pForm, const QString &stringName )
    : FRObject( pForm, stringName )
{
}

FRPushButton::~FRPushButton()
{
}

void FRPushButton::setName( const QString &s )
{
    FRObject::setName( s );
    if ( getProxy() )
    {
        QPushButton *p = (QPushButton*)getWidget();
        p->setText( getName() );
    }
}

void FRPushButton::setCode( const QString &s )
{
    FRObject::setCode( s );
}

void FRPushButton::setComment( const QString &s )
{
    FRObject::setComment( s );
}

void FRPushButton::setProxy( DGraphicsProxyItem *p )
{
    Q_ASSERT( p ); 

printf( "[PAH][%s][%s][%d]\n", __FILE__, __FUNCTION__, __LINE__ );
    FRObject::setProxy( p );
    QPushButton *pButton = new QPushButton();
    pButton->setText( getName() );
    pButton->setEnabled( false );
    ((FRGraphicsProxyObject*)p)->setWidget( pButton );
    rect = p->getItem()->boundingRect();
    doSinksSync();
}

QPixmap FRPushButton::getIcon()
{
    return QPixmap( ":FR/PushButton" );
}

