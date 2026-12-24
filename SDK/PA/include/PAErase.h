/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAErase
#define H_PAErase

#include <PASErase.h>

#include "PAToolFree.h"

class PAErase : public PAToolFree
{
    Q_OBJECT
public:
    PAErase( PAPaint *pLayer );

    virtual QRectF getRect() { return r; }

    void doPress( PMouseEvent *pEvent ) override;
    void doMove( PMouseEvent *pEvent ) override;
    void doRelease( PMouseEvent *pEvent ) override;

protected:
    // settings: refs
    SSetting *pSettingErase;
    // settings: copies - which may get edited here
    PASErase::Shapes nShape;
    QSize   size;
    QImage  image;  
    //
    Qt::MouseButton button  = Qt::NoButton;
    QRectF               r;                  /*!< cursor rect                                                            */
    QColor              colorTransparent;   /*!< fully transparent (Qt::transparent is not quite fully transparent)     */
    int                 nWidth;             /*!< width - from current pen config                                        */
    QImage              imageEraser;

    QImage  getEraserImage();
    QSize   getEraserSize();

    void doPaint( QPainter *pPainter, bool bCommit = true );

    void doErase( QPainter *pPainter, const QRectF & );
    void doErasePen( QPainter *pPainter, const QRectF & );
    void doEraseEllipse( QPainter *pPainter, const QRectF & );
    void doEraseRectangle( QPainter *pPainter, const QRectF & );
    void doEraseCross( QPainter *pPainter, const QRectF & );
    void doEraseImage( QPainter *pPainter, const QRectF & );

    void doDrawState( const QPointF & );
    void doIdleState();

protected slots:
    virtual void slotRefreshPen() override;
    virtual void slotRefreshErase();

private:
    QImage *getMask( QImage *pImage );

    void doErase( const QRectF &rect, const QImage &imageMask, QImage *pImageCanvas, const QColor &colorMask );
};

#endif
