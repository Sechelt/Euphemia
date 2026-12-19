#ifndef H_FRDateTimeEdit
#define H_FRDateTimeEdit

#include "FRObject.h"

class FRForm;

class FRDateTimeEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRDateTimeEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRDateTimeEdit();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Date Time Edit" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


