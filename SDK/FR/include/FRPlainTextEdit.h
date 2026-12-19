#ifndef H_FRPlainTextEdit
#define H_FRPlainTextEdit

#include "FRObject.h"

class FRForm;

class FRPlainTextEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRPlainTextEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRPlainTextEdit();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Plain Text Edit" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


