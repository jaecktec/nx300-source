# for i18n
# if ENABLE(TIZEN_INTERNATIONAL_TEXT_SUPPORT)
SET(POFILES en.po ko_KR.po es_ES.po fr_FR.po zh_TW.po pt_PT.po ru_RU.po zh_CN.po tr_TR.po th_TH.po)
MESSAGE("-- Supported po file : en.po, ko_KR.po, es_ES.po, fr_FR.po. zh_TW.po, pt_PT.to, ru_RU.po, zh_CN.po, tr_TR.po, th_TH.po")
SET(MSGFMT "/usr/bin/msgfmt")

SET(WEBKIT_EFL_POFILE_DIR share/${WebKit_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/locale)

FOREACH(pofile ${POFILES})
    SET(pofile ${WEBKIT_DIR}/efl/po_tizen/${pofile})
    GET_FILENAME_COMPONENT(absPofile ${pofile} ABSOLUTE)
    GET_FILENAME_COMPONENT(lang ${absPofile} NAME_WE)
    SET(moFile ${WEBKIT_DIR}/efl/po_tizen/${lang}.mo)
    ADD_CUSTOM_COMMAND(
        OUTPUT ${moFile}
        COMMAND ${MSGFMT} -o ${moFile} ${absPofile}
        DEPENDS ${absPofile}
    )
    INSTALL(FILES ${moFile}
        DESTINATION ${WEBKIT_EFL_POFILE_DIR}/${lang}/LC_MESSAGES RENAME ${PROJECT_NAME}.mo)
    SET(moFiles ${moFiles} ${moFile})
ENDFOREACH(pofile)

ADD_CUSTOM_TARGET(po ALL DEPENDS ${moFiles})
# endif //TIZEN_INTERNATIONAL_TEXT_SUPPORT
