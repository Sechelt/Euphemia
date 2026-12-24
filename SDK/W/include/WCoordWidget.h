/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WCoordWidget
#define H_WCoordWidget

#include "W.h"

class WCoordWidget : public QLabel
{
    Q_OBJECT
public:
    WCoordWidget( QWidget *pParent, const QString &stringLabel = QString() );

public slots:
    void slotCoord( int nCellX, int nCellY );
    void slotCoord( qreal nPixelX, qreal nPixelY );
    void slotCoord( const QPoint &pointCell );
    void slotCoord( const QPointF &pointPixel );

protected:
    QString stringLabel;
};

#endif 

