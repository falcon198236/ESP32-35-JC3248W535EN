#include "kp.h"
#include "string.h"

const I18N i18n_kp[] = { 
	{ "OK", "확인" },
	{ "Cancel", "취소" },
	{ "Do you want to power off?", "전원을 차단하겠습니까?" },
	{ "WIFI", "망" },
	{ "ACTIVE", "활성화" },
	{ "SAVE", "보관" },
	{ "RESET", "재설정" },
	{ "STREAM PORT", "화상포구"},
	{ "CTRL PORT",	"조종포구"},
	{ "Save successfully.", "성과적으로 보관되였습니다."},
	{ "Reset successfully.", "설정정보가 재설정되였습니다."},
	{"\0",""},
};
const char* _(char* txt)
{
	int size = sizeof(i18n_kp) / (sizeof(I18N));
	const char *kp = txt;
	int i = 0;
	while (1)
	{
		if (i18n_kp[i].en[0] == '\0')break;
		if(!strcmp(txt, i18n_kp[i].en)) {
			return i18n_kp[i].kp;
		}
		i++;
		if (i >= size) break;
	}
	return kp;
}