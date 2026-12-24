/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_AWScratchWidget
#define H_AWScratchWidget

#include <QtWidgets>

class AWScratchSwatch : public QWidget
{
    Q_OBJECT
public:
    AWScratchSwatch( QWidget *pParent );

    void setImage( const QImage &image );

protected:
    void paintEvent( QPaintEvent *pEvent );

private:
    QImage image;
};


class AWScratchWidget : public QWidget
{
    Q_OBJECT
public:
    AWScratchWidget( QWidget *pParent );

    void setMax( int );

    QImage getImage();

    void doAppend( const QImage &, const QIcon &icon = QIcon( ":W/paste" ) );                    /*!< an image to paste and for AWScratchSwatch   */
    void doAppend( const QString &, const QImage &, const QIcon &icon = QIcon( ":W/paste" ) );   /*!< xml to paste and image for AWScratchSwatch  */
    void doClear();
    void doEnableAdd( bool b = true );

signals:
    void signalAdd();
    void signalPaste( const QVariant & );

protected:
    QVector<QIcon>      vectorIcons;
    QVector<QImage>     vectorImages;
    QVector<QVariant>   vectorData;

    AWScratchSwatch *   pSwatch;
    QSlider *           pSlider;
    QToolButton *pAdd;
    QToolButton *pRemove;
    QToolButton *pPaste;        // ":W/paste", ":DR/Draw", ":PA/Paint"
    int nMax = 10;

    void setPasteIcon( int n );

protected slots:
    void slotSlider( int );
    void slotRemove();
    void slotPaste();
};

#endif 

