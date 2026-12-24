/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRLine
#define H_DRLine

#include "DRObject.h"

#include <LSLine.h>

class DRLine : public DRObject
{
    Q_OBJECT
public:
    DRLine( DRDraw *pCanvas, const QPointF &pointPos = QPointF() );
    virtual ~DRLine();

    virtual QPainterPath shape() const;

    virtual QPixmap     getIcon() override;
    virtual QRectF      getRect() const override { return QRectF( lineEnds.pointBegin, lineEnds.pointEnd ).normalized(); }
    virtual QImage      getImage() override;
    virtual LHandle *   getGrab( const QPointF &pointPos, bool bSizing = false ) override;
    QPointF             getBegin()  { return lineEnds.pointBegin;    }
    QPointF             getEnd()    { return lineEnds.pointEnd;      }

    virtual void doMoveBy( const QPointF &point ) override;
    virtual void doMove( LHandle *, const QPointF & ) override;
    virtual void doDrop( LHandle *, const QPointF &point = QPointF() ) override;

    // save/load
    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool        doLoad( QDomElement *pdomElem ) override;

protected:
    LSLine *    pSettingLine;
    LLineEnds  lineEnds;

    // index of handles
    int nIndexHandleMove    = 0;
    int nIndexHandleBegin   = 1;
    int nIndexHandleEnd     = 2;

    virtual void doDraw( QPainter * ) override;
    virtual void doDrawLineEnds( QPainter *pPainter );

    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;

    virtual void doCreateHandlesStandard() override;
    virtual void doSyncHandlesStandard() override;

protected slots:
    virtual void slotRefreshLine();
};

#endif
