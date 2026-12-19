#ifndef H_FRComboBox
#define H_FRComboBox

#include "FRObject.h"

class FRForm;

class FRComboBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRComboBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRComboBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Combo Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


