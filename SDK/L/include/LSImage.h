/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSImage
#define H_LSImage

#include <W.h>

#include "SSetting.h"

/*!
 * \brief Preferences/Context settings.
 * 
 * \author pharvey (4/21/23)
 */
class LSImage : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(QPixmap pixmap READ getPixmap WRITE setPixmap NOTIFY signalChanged)
    Q_PROPERTY(W::WImagePlacements nPlacement READ getPlacement WRITE setPlacement NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nColorMode READ getImageColorMode WRITE setImageColorMode NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nAlphaDither READ getImageAlphaDither WRITE setImageAlphaDither NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nDither READ getImageDither WRITE setImageDither NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nDitherMode READ getImageDitherMode WRITE setImageDitherMode NOTIFY signalChanged)
public:
    LSImage();

    void setPixmap( const QPixmap & );
    void setPlacement( W::WImagePlacements );
    void setImageColorMode( Qt::ImageConversionFlag );
    void setImageAlphaDither( Qt::ImageConversionFlag );
    void setImageDither( Qt::ImageConversionFlag );
    void setImageDitherMode( Qt::ImageConversionFlag );

    void setSelected( const QPixmap &, W::WImagePlacements );
    void setSelected( Qt::ImageConversionFlag, Qt::ImageConversionFlag, Qt::ImageConversionFlag, Qt::ImageConversionFlag );

    QPixmap                 getPixmap()             { return pixmap;        }
    W::WImagePlacements     getPlacement()          { return nPlacement;    }
    Qt::ImageConversionFlag getImageColorMode()     { return nColorMode;    }
    Qt::ImageConversionFlag getImageAlphaDither()   { return nAlphaDither;  }
    Qt::ImageConversionFlag getImageDither()        { return nDither;       }
    Qt::ImageConversionFlag getImageDitherMode()    { return nDitherMode;   }

    virtual QWidget *   getButton( QWidget *pParent ) override;
    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
    virtual QWidget *   getSwatch( QWidget *pParent ) override;
    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    // values last set by a object
    QPixmap                 pixmap          = QPixmap( ":DR/Image" );
    W::WImagePlacements     nPlacement      = W::WImagePlacementScaled;
    Qt::ImageConversionFlag nColorMode      = Qt::AutoColor;
    Qt::ImageConversionFlag nAlphaDither    = Qt::ThresholdAlphaDither;
    Qt::ImageConversionFlag nDither         = Qt::DiffuseDither;
    Qt::ImageConversionFlag nDitherMode     = Qt::AutoDither;
    // values last set by a control
    QPixmap                 pixmap2         = QPixmap( ":DR/Image" );
    W::WImagePlacements     nPlacement2     = W::WImagePlacementScaled;
    Qt::ImageConversionFlag nColorMode2     = Qt::AutoColor;
    Qt::ImageConversionFlag nAlphaDither2   = Qt::ThresholdAlphaDither;
    Qt::ImageConversionFlag nDither2        = Qt::DiffuseDither;
    Qt::ImageConversionFlag nDitherMode2    = Qt::AutoDither;
};

/*!
 * \brief A tool button to invoke a dialog/panel to edit.
 * 
 * Tool buttons are small so button always shows a standard image icon - not the selected pixmap (which will often be much larger). 
 * 
 * \author pharvey (9/29/25)
 */
class LSImageButton : public QToolButton
{
    Q_OBJECT
public:
    LSImageButton( QWidget *pParent );

public slots:
    void slotRefresh();

protected:
    LSImage *pSetting;

protected slots:
    void slotClicked();
};

/*!
 * \brief Edit LSImage using a widget which can be used in a tool bar. 
 *  
 * \author pharvey (9/29/25)
 */
class LSImageToolBar : public QWidget
{
    Q_OBJECT
public:
    LSImageToolBar( QWidget *pParent );

public slots:
    void slotRefresh();

protected:
    LSImage *          pSetting;
    LSImageButton *    pImageButton;
    QComboBox *        pPlacement;
    QToolButton *      pMore;

protected slots:
    void slotChangedPlacement( int nIndex );
    virtual void slotMore();
};

/*!
 * \brief Panel for editing a LSImage.
 *  
 * Vertical layout. 
 * Includes all details. 
 *  
 * \author pharvey (9/29/25)
 */
class LSImagePanel : public QWidget
{
    Q_OBJECT
public:
    LSImagePanel( QWidget *pParent = nullptr );

public slots:
    void slotRefresh();

protected:
    LSImage *pSetting;

    LSImageButton * pImageButton;
    QComboBox *     pPlacement;
    // nImageConversion
    QComboBox *     pColorMode;
    QComboBox *     pDither;
    QComboBox *     pAlphaDither;
    QComboBox *     pDitherMode;

protected slots:
    void slotChangedPlacement( int nIndex );
    void slotImageColorMode( int );
    void slotImageAlphaDither( int );
    void slotImageDither( int );
    void slotImageDitherMode( int );
};

/*!
 * \brief Swatch (example) for a LSImage.
 *  
 * \author pharvey (9/29/25)
 */
class LSImageSwatch : public QWidget
{
    Q_OBJECT
public:
    LSImageSwatch( QWidget *pParent );

public slots:
    void slotRefresh();

protected:
    LSImage *  pSetting;
    QPixmap     pixmap;

    void paintEvent( QPaintEvent *pEvent );
    QSize sizeHint() const;
};

#endif


