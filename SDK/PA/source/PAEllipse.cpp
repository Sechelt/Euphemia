/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PAEllipse.h"

#include "PAPaint.h"

#include <SSettings.h>

PAEllipse::PAEllipse( PAPaint *pLayer )
    : PARectangle( pLayer )
{
}

void PAEllipse::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // apply context
    // render has already been set in pGraphics
    pPainter->setPen( pen );
    // paint
    pPainter->drawEllipse( r.normalized() );                         
}

PAEllipseFilled::PAEllipseFilled( PAPaint *pLayer )
    : PAEllipse( pLayer )
{
}

void PAEllipseFilled::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // apply context
    // render has already been set in pGraphics
    pPainter->setPen( pen );
    if ( brush.style() == Qt::NoBrush ) brush.setStyle( Qt::SolidPattern );
    pPainter->setBrush( brush );

    // paint
    pPainter->drawEllipse( r.normalized() );                         
}


