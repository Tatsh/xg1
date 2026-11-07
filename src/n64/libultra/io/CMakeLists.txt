add_library(xg1_n64_libultra_io STATIC)
target_link_libraries(xg1_n64_libultra_io PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_io)

xg1_add_ido_sources(xg1_n64_libultra_io
  aidevicebusy.c
  aisetnextbuf.c
  contgetquery.c
  contreaddata.c
  contaddresscrc.c
  contgetinit.c
  contpackrequest.c
  contdatacrc.c
  idchecksum.c
  leointerrupt.c
  contstartquery.c
  pfsallocatefile.c
  pfsselectbank.c
  picreateaccessqueue.c
  pigetaccess.c
  pfsfillpage.c
  pfscheckid.c
  pfschecker.c
  pfsdeletefile.c
  pfsgetinit.c
  pfsrequestdata.c
  pfsreadwritefile.c
  pfsresizefile.c
  pigetcmdq.c
  pirawread.c
  pirawdma.c
  pirelaccess.c
  sidevicebusy.c
  sirelaccess.c
  sicreateaccessqueue.c
  sigetaccess.c
  sirawread.c
  sirawwrite.c
  sirawdma.c
  spdevicebusy.c
  sprawdma.c
  spgetstatus.c
  spsetpc.c
  spsetstatus.c
  sptaskstartgo.c
  sptaskyield.c
  sptaskyielded.c
  sumcalc.c)
