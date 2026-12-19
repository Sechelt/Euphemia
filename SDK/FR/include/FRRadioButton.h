#ifndef H_FRRadioButton
#define H_FRRadioButton

#include "FRObject.h"

class FRForm;

class FRRadioButton : public FRWidget
{
    Q_OBJECT
public:

    explicit FRRadioButton( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRRadioButton();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Radio Button" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


