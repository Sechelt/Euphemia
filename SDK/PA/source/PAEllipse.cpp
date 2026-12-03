/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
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


