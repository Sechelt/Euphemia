#ifndef H_FRLabel
#define H_FRLabel

#include <WTextAlignWidget.h>
#include <WBitmapButton.h>

#include "FRWidget.h"

class FRLabel : public FRWidget
{
    Q_OBJECT
public:

    explicit FRLabel( FRForm *pForm, const QString &stringName = QString() );
    ~FRLabel();

    void setText( const QString & );
    void setAlignment( Qt::Alignment );      
    void setPixmap( const QPixmap & );
    void setScaledContents( bool );
    void setTextFormat( Qt::TextFormat );
    void setWordWrap( bool );

    QPixmap         getIcon() override;
    AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    QString         getFriendlyClassName() override { return tr( "Label" ); }
    QString         getText()           { return stringText;        }
    Qt::Alignment   getAlignment()      { return nAlignment;        }
    QPixmap         getPixmap()         { return pixmap;            }
    bool            getScaledContents() { return bScaledContents;   }
    Qt::TextFormat  getTextFormat()     { return nTextFormat;       }
    bool            getWordWrap()       { return bWordWrap;         }

    QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    bool doLoad( QDomElement *pdomElem ) override;
    void doCreateObject( FRFormEditorCanvas *pParent ) override;

signals:
    void signalChangedText( const QString & );
    void signalChangedAlignment( Qt::Alignment );
    void signalChangedPixmap( const QPixmap & );
    void signalChangedScaledContents( bool );
    void signalChangedTextFormat( Qt::TextFormat );
    void signalChangedWordWrap( bool );

public slots:
    void slotText( const QString & );
    void slotAlignment( Qt::Alignment );
    void slotPixmap( const QPixmap & );
    void slotScaledContents( bool );
    void slotTextFormat( Qt::TextFormat );
    void slotWordWrap( bool );

protected:
    QString         stringText;
    Qt::Alignment   nAlignment      = Qt::AlignCenter;
    QPixmap         pixmap;
    bool            bScaledContents = false;
    Qt::TextFormat  nTextFormat     = Qt::PlainText;
    bool            bWordWrap       = false;
};

class FRLabelPropWidget : public QWidget
{
    Q_OBJECT
public:
    FRLabelPropWidget( FRLabel *pLabel, QWidget *pParent, Qt::Orientation n = Qt::Vertical, bool bComboText = false );

public slots:
    void slotText( const QString & );
    void slotAlignment( Qt::Alignment n );
    void slotPixmap( const QPixmap & );
    void slotScaledContents( bool );
    void slotTextFormat( Qt::TextFormat );
    void slotWordWrap( bool );

protected:
    FRLabel *               pLabel;
    QLineEdit *             pLineEditText;
    WTextAlignWidget *      pAlign;
    WBitmapButton *         pPixmap;
    QCheckBox *             pScaledContents;
    QComboBox *             pTextFormat;
    QCheckBox *             pWordWrap;

protected slots:
    void slotTextFormatSelected( int nIndex );
};

#endif


