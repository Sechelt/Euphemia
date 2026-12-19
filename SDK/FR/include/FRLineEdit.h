#ifndef H_FRLineEdit
#define H_FRLineEdit

#include "FRObject.h"

class FRForm;

class FRLineEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRLineEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLineEdit();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Line Edit" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


