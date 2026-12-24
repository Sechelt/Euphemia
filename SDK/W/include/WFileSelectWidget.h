/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WFileSelectWidget
#define H_WFileSelectWidget

#include "W.h"

class WFileSelectWidget : public QWidget
{
    Q_OBJECT
public:
    WFileSelectWidget( const QString &stringFileName, const QString &stringFileSpec, bool bNew, QWidget *pWidgetParent );

    void setFileName( const QString &s ) { pFileName->setText( s ); }

    QString getFileName() { return pFileName->text(); }

protected:
    QString         stringFileSpec;
    QLineEdit *     pFileName;
    QPushButton *   pNew = nullptr;
    QPushButton *   pOpen;

protected slots:
    void slotNew();
    void slotOpen();
};

#endif 

