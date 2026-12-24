/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSText.h"

#include <SFont.h>

LSText::LSText()
{
    pText        = (SText*)g_SSettings->getSetting( "SText" ); Q_ASSERT( pText );
    pTextContent = (STextContent*)g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pText );
}

QWidget *LSText::getButton( QWidget *pParent )
{
    return pText->getButton( pParent );
}

QWidget *LSText::getToolBar( QWidget *pParent )
{
    return new LSTextToolBar( pParent );
}

QWidget *LSText::getPanel( QWidget *pParent )
{
    return pTextContent->getPanel( pParent );
}

QWidget *LSText::getAdditionalPanels( QWidget *pParent )
{
    QToolBox *p = new QToolBox( pParent );
    p->addItem( pText->getPanel( p ), QIcon(), "Format" );
    return p;
}

void LSText::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Text"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSText::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    Q_UNUSED( pdomDoc );
    Q_UNUSED( pdomElem );
}

void LSText::doLoad( QDomElement *pdomElem )
{
    Q_UNUSED( pdomElem );
}

LSTextToolBar::LSTextToolBar( QWidget *pParent )
    : STextContentToolBar( pParent )
{
    setObjectName( "LSTextToolBar" );
}

void LSTextToolBar::slotMore()
{
    LSText *pSetting = (LSText*)g_SSettings->getSetting( "LSText" ); Q_ASSERT( pSetting );
    pSetting->doDialog( this );
}


