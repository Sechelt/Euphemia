#ifndef H_FRLineEdit
#define H_FRLineEdit

#include <WTextAlignWidget.h>

#include "FRWidget.h"

class FRLineEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRLineEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLineEdit();

    void setText( const QString &s );
    void setAlignment( Qt::Alignment n );
    void setEchoMode( QLineEdit::EchoMode n );
    void setInputMask( const QString &s );
    void setMaxLength( int n );
    void setReadOnly( bool b ); 

    QPixmap             getIcon() override;
    AWDataWidget *      getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    AWPropWidget *      getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    QString             getFriendlyClassName() override { return tr( "Line Edit" ); }
    QString             getText()           { return stringText;        }
    Qt::Alignment       getAlignment()      { return nAlignment;        }
    QLineEdit::EchoMode getEchoMode()       { return nEchoMode;         }
    QString             getInputMask()      { return stringInputMask;   }
    int                 getMaxLength()      { return nMaxLength;        }
    bool                getReadOnly()       { return bReadOnly;         }

    QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    bool doLoad( QDomElement *pdomElem ) override;
    void doCreateObject( FRFormEditorCanvas *pParent ) override;

signals:
    void signalChangedText( const QString & );
    void signalChangedAlignment( Qt::Alignment );
    void signalChangedEchoMode( QLineEdit::EchoMode );
    void signalChangedInputMask( const QString & );
    void signalChangedMaxLength( int );
    void signalChangedReadOnly( bool );

public slots:
    void slotText( const QString & );
    void slotAlignment( Qt::Alignment );
    void slotEchoMode( QLineEdit::EchoMode );
    void slotInputMask( const QString & );
    void slotMaxLength( int );
    void slotReadOnly( bool );

protected:
    QString             stringText;
    Qt::Alignment       nAlignment      = Qt::AlignLeft | Qt::AlignVCenter;
    QLineEdit::EchoMode nEchoMode       = QLineEdit::Normal;
    QString             stringInputMask;
    int                 nMaxLength      = 32767;
    bool                bReadOnly       = false;
};

class FRLineEditPropWidget : public QWidget
{
    Q_OBJECT
public:
    FRLineEditPropWidget( FRLineEdit *pObject, QWidget *pParent, Qt::Orientation n = Qt::Vertical );

public slots:
    void slotText( const QString & );
    void slotAlignment( Qt::Alignment );
    void slotEchoMode( QLineEdit::EchoMode );
    void slotInputMask( const QString & );
    void slotMaxLength( int );
    void slotReadOnly( bool );

protected:
    FRLineEdit *            pObject;

    QLineEdit *             pLineEditText;
    WTextAlignWidget *      pAlignment;
    QComboBox *             pEchoMode;
    QLineEdit *             pInputMask;
    QSpinBox *              pMaxLength;
    QCheckBox *             pReadOnly;

protected slots:
    void slotEchoModeSelected( int nIndex );
};



#endif


