/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_SAPreferencesDialog
#define H_SAPreferencesDialog

#include <CBD.h>

class SAPreferencesDialog : public QDialog
{
    Q_OBJECT
public:
    SAPreferencesDialog( QWidget *pParent = nullptr );

    static void doPreferences( QWidget *pParent );

protected:
    QSplitter *     pSplitter; 
    QTreeWidget *   pTree;
    QStackedWidget *pPanel;

    void doLoadState();
    void doSaveState();

protected slots:
    void slotItemActivated( QTreeWidgetItem *, int );
    void slotOk();
    void slotRejected();
};

/*!
 * \brief View/edit startup options. 
 *  
 * These are stored using QSettings (not SSettings). 
 * 
 * \author pharvey (3/21/23)
 */
class SAPreferencesStartUpPanel : public QWidget
{
    Q_OBJECT
public:
    SAPreferencesStartUpPanel( QWidget *pParent );

protected:
    QCheckBox *pRestoreState;      
    QCheckBox *pSplash;      

protected slots:
    void slotRestoreState( Qt::CheckState );
    void slotSplash( Qt::CheckState );
};

#endif
