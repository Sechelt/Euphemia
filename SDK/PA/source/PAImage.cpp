/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PAImage.h"

#include <SSettings.h>
#include <LGraphicsObject.h>
#include <LGraphicsScene.h>
#include <LGraphicsView.h>

#include "PAPaint.h"

PAImage::PAImage( PAPaint *pCanvas )
    : PARectangle( pCanvas )
{
    pSettingImage = (LSImage*)g_SSettings->getSetting( "LSImage" ); Q_ASSERT(pSettingImage);
    slotRefreshImage();
    connect( pSettingImage, SIGNAL(signalChanged()), SLOT(slotRefreshImage()) );
}

PAImage::~PAImage()
{
}

void PAImage::setPixmap( const QPixmap &i )
{
    pixmap = i;
    update();
}

void PAImage::doPaint( QPainter *pPainter, bool bCommit )
{
    if ( nState == StateIdle ) return;

    // apply context
    pPainter->setPen( pen );
    pPainter->setBrush( brush );

    // draw shape
    switch ( nPlacement )
    {
        case W::WImagePlacementNormal: // cropped as needed
            {
                pPainter->save();                 
                pPainter->setClipRect( r );
                pPainter->drawPixmap( r.topLeft(), pixmap );
                pPainter->restore();
            }
            break;
        case W::WImagePlacementTiled:
            pPainter->drawTiledPixmap( r, pixmap );
            break;
        case W::WImagePlacementScaled:
            pPainter->drawPixmap( r.toRect(), pixmap );
            break;
    }
    doPaintText( pPainter );
}

void PAImage::slotRefreshImage()
{
    pixmap = pSettingImage->getPixmap();
    nPlacement = pSettingImage->getPlacement();
    update();
}

