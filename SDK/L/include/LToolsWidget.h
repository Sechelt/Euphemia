/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_LToolsWidget
#define H_LToolsWidget

#include "LFile.h"

class WIconLayout;

/*!
 * \class LToolsWidget
 * \brief Displays the current tool actions. 
 * 
 * \author pharvey (2026-10-20)
 */
class LToolsWidget : public QSplitter
{
    Q_OBJECT
public:
    LToolsWidget( QWidget *pParent );
    ~LToolsWidget();

    void setLayers( LFile *p );

protected:
    LFile * pLayers = nullptr;
    LLayer *pLayer  = nullptr;

    QSplitter *         pSplitter               = nullptr;

    bool                bPanelArea              = false;        /*!< true to show the panel for the selected tool                                       */
    QScrollArea *       pScrollAreaTools        = nullptr;
    QWidget *           pScrollableWidgetTools  = nullptr;
    QActionGroup *      pActionGroup            = nullptr;
    QVector<QAction*>   vectorActions;
    int                 nTool                   = -1;
    bool                bSelectionToolConfig    = false;        /*!< true if we get tool config based upon selection ie tool is a selector/manipulator   */

    QScrollArea *       pScrollAreaPanel        = nullptr;
    QWidget *           pScrollableWidgetPanel  = nullptr;

    void doConnectLayers( LFile *p );
    void doDisconnectLayers();
    void doConnectLayer( LLayer *p );
    void doDisconnectLayer();
    void doConnectTool( int n );
    void doDisconnectTool();

    void doInitActions( QVector<LTool> vectorTools );
    void doFiniActions();
    void doInitButtons();
    void doFiniButtons();

    void doInitPanel();
    void doFiniPanel();

    void doNewPanelArea();
    void doDeletePanelArea();

    void doLoadState();
    void doSaveState();

protected slots:
    void slotShowPanel( bool );
    void slotTriggered( QAction * );
    void slotChangedCurrent();
    void slotChangedTool();
    void slotSelectionChanged();
};

#endif
