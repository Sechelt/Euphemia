#ifndef H_FRDateEdit
#define H_FRDateEdit

#include "FRObject.h"

class FRForm;

class FRDateEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRDateEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRDateEdit();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Date Edit" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


