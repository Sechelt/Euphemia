/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PASelectEllipse
#define H_PASelectEllipse

#include "PASelectRectangle.h"

class PASelectEllipse : public PASelectRectangle
{
    Q_OBJECT
public:
    PASelectEllipse( PAPaint *pLayer );

    virtual QImage getCopy() override;

    virtual void  doCut() override;
    virtual void  doCopy() override;
    virtual void  doDelete() override;

protected:
    virtual QImage getMask() override;

    virtual void doPaint( QPainter *, bool bCommit = true ) override;
};

#endif
