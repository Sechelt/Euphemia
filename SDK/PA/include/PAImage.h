/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAImage
#define H_PAImage

#include <LSImage.h>

#include "PARectangle.h"

/*!
 * \brief An image rendered into the rect using placement.
 * 
 * The underlying image is a QPixmap as it is best for presentation on a screen.
 * The pixmap is saved as a QImage as that is best for IO.
 * 
 * \author pharvey (2026-12-04)
 */
class PAImage : public PARectangle
{
    Q_OBJECT
public:
    PAImage( PAPaint *pCanvas );
    virtual ~PAImage();

    virtual void setPixmap( const QPixmap & );

protected:
    // settings
    LSImage *           pSettingImage;
    QPixmap             pixmap;
    W::WImagePlacements nPlacement;

    virtual void doPaint( QPainter *, bool bCommit = true  ) override;

protected slots:
    void slotRefreshImage();
};

#endif

