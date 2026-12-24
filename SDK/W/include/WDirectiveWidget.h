/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef WDIRECTIVEWIDGET_H
#define WDIRECTIVEWIDGET_H

#include "W.h"

class WDirectiveWidget : public QWidget
{
    Q_OBJECT
public:
    WDirectiveWidget( const QIcon &icon, QTableWidget *pTableWidget, QWidget *pParent );
    ~WDirectiveWidget();
    
signals:
    void signalDo();
    void signalDo( int nRow );

protected:
    QAction *       pActionSelect;
    QPushButton *   pButtonDo;
    QToolButton *   pButtonSelect;
    QTableWidget *  pTableWidget;

protected slots:
    virtual void slotDo();
    virtual void slotSelect();
    virtual void slotItemClicked( QTableWidgetItem *pItem );
};

#endif 

