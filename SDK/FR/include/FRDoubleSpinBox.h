#ifndef H_FRDoubleSpinBox
#define H_FRDoubleSpinBox

#include "FRObject.h"

class FRForm;

class FRDoubleSpinBox : public FRWidget
{
    Q_OBJECT
public:

    explicit FRDoubleSpinBox( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRDoubleSpinBox();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Double Spin Box" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


