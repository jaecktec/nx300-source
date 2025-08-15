# for i18n
# if ENABLE(TIZEN_ERROR_PAGE)
SET(POFILES bg.po de-DE.po en-US.po es-ES.po et.po fr-FR.po ha.po hy.po it.po ko-KR.po ml.po nl.po pt-BR.po ru.po sr.po th.po vi.po zh-TW.po bn.po de.po en.po es-PE.po eu.po fr.po he.po id.po ja-JP.po ko.po mr.po no.po pt-PT.po sinhala.po sv.po tr-TR.po yo.po zyyyh.po ar.po ca.po el-GR.po es-AR.po es-US.po farsi.po ga.po hi.po igbo.po ka.po lt.po ms.po or.po pt.po sk.po sw.po tr.po zh-CN.po as.po cs.po el.po es-CL.po es-VE.po fi.po gl.po hr.po is.po kk.po lv.po ne.po pa.po ro.po sl.po ta.po uk.po zh-HK.po az.po da.po en-PH.po es-CO.po es.po fr-CA.po gu.po hu.po it-IT.po kn.po mk.po nl-NL.po pl.po ru-RU.po sq.po te.po ur.po zh-SG.po)
MESSAGE("-- Supported po file : bg.po de-DE.po en-US.po es-ES.po et.po fr-FR.po ha.po hy.po it.po ko-KR.po ml.po nl.po pt-BR.po ru.po sr.po th.po vi.po zh-TW.po bn.po de.po en.po es-PE.po eu.po fr.po he.po id.po ja-JP.po ko.po mr.po no.po pt-PT.po sinhala.po sv.po tr-TR.po yo.po zyyyh.po ar.po ca.po el-GR.po es-AR.po es-US.po farsi.po ga.po hi.po igbo.po ka.po lt.po ms.po or.po pt.po sk.po sw.po tr.po zh-CN.po as.po cs.po el.po es-CL.po es-VE.po fi.po gl.po hr.po is.po kk.po lv.po ne.po pa.po ro.po sl.po ta.po uk.po zh-HK.po az.po da.po en-PH.po es-CO.po es.po fr-CA.po gu.po hu.po it-IT.po kn.po mk.po nl-NL.po pl.po ru-RU.po sq.po te.po ur.po zh-SG.po")

SET(MSGFMT "/usr/bin/msgfmt")

SET(WEBKIT2_EFL_POFILE_DIR share/${WebKit2_LIBRARY_NAME}-${PROJECT_VERSION_MAJOR}/locale)

FOREACH(pofile ${POFILES})
    SET(pofile ${WEBKIT2_DIR}/UIProcess/efl/po_tizen/${pofile})
    GET_FILENAME_COMPONENT(absPofile ${pofile} ABSOLUTE)
    GET_FILENAME_COMPONENT(lang ${absPofile} NAME_WE)
    SET(moFile ${WEBKIT2_DIR}/UIProcess/efl/po_tizen/${lang}.mo)
    ADD_CUSTOM_COMMAND(
        OUTPUT ${moFile}
        COMMAND ${MSGFMT} -o ${moFile} ${absPofile}
        DEPENDS ${absPofile}
    )
    INSTALL(FILES ${moFile}
        DESTINATION ${WEBKIT2_EFL_POFILE_DIR}/${lang}/LC_MESSAGES RENAME ${PROJECT_NAME}.mo)
    SET(moFiles ${moFiles} ${moFile})
ENDFOREACH(pofile)

ADD_CUSTOM_TARGET(po ALL DEPENDS ${moFiles})
# endif //TIZEN_ERROR_PAGE