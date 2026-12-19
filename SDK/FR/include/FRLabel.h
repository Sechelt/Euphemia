#ifndef H_FRLabel
#define H_FRLabel

#include <W.h>
#include <WTextHAlignComboBox.h>
#include <WTextVAlignComboBox.h>

#include "FRObject.h"

class FRForm;

class FRLabel : public FRWidget
{
    Q_OBJECT
public:

    explicit FRLabel( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLabel();

    virtual void setName( const QString &sringName ) override;      

    virtual QPixmap         getIcon() override;
//    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual QString         getFriendlyClassName() override { return tr( "Label" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};

class FRLabelPropWidget : public QWidget
{
    Q_OBJECT
public:
    FRLabelPropWidget( FRLabel *pLabel, QWidget *pParent );

protected slots:
    virtual void slotText();

protected:
    FRLabel *               pLabel;
    QLabel *                pWidget;
    QLineEdit *             pLineEditText;
    WTextHAlignComboBox *   pJustify;
    WTextVAlignComboBox *   pAlign;

protected slots:
    virtual void slotModified();
};

#endif


