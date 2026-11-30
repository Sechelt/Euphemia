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

#include <SText.h>
#include <STextContent.h>

#include "DRRectangleBase.h"

class DRSText;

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
    DRSText *pSettingText;

    virtual void doDraw( QPainter * ) override;
    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;

protected slots:
    virtual void slotRefreshRectangle() override;
};

/*!
 * \brief DRText settings.
 * 
 * This provides settings for DRText.
 * We do not display a rect so we want to ignore pen and brush in our settings.
 * 
 * \author pharvey (2026-11-23)
 */
class DRSText : public SSetting 
{
    Q_OBJECT
public:
    DRSText();

    SText *         pText;
    STextContent *  pTextContent;

    // no need for DRSRectangle, DRSRectangleBase, or even DRSObject stuff here
    // we just use SText and STextContent
    virtual QWidget *   getButton( QWidget *pParent ) override;
    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;                       
};

/*!
 * \brief Tool bar widget for DRSText.
 * 
 * We have this because we need to invoke a dialog for DRSText not STextContent.
 * 
 * \author pharvey (2026-11-27)
 */
class DRSTextToolBar : public STextContentToolBar
{
    Q_OBJECT
public:
    DRSTextToolBar( QWidget *pParent );

protected slots:
    virtual void slotMore() override;
};

#endif
