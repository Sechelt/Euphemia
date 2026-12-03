/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRText
#define H_DRText

#include "DRRectangleBase.h"

/*!
 * \brief Text with the rectangle not displayed.
 * 
 * This dumbs-down DRRectangleBase to display text only - no rect. 
 * 
 * NEED TO HAVE THE DERIVED FROM DRObject TO AVOID bBind ETC BEING CHANGED ON US
 * IE IN A MULTI OBJECT SELECT WITH Drrectangle AS THE PREFERRED OBJECT
 * 
 * 
 * \author pharvey (2026-11-23)
 */
class DRText : public DRRectangleBase
{
    Q_OBJECT
public:
    DRText( DRDraw *pCanvas, const QPointF &pointPos = QPointF() );

    virtual QPixmap     getIcon() override;

protected:
    virtual void doDraw( QPainter * ) override;
    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;

protected slots:
    virtual void slotRefreshRectangle() override; // just we can noop it
};

#endif
