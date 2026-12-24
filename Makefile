#---------------------------------------------------------------------------------------------------------------------
# Heroes of Atlantis - GBA (Butano C++20)
#---------------------------------------------------------------------------------------------------------------------
TARGET      	:=  heroes_of_atlantis
BUILD       	:=  build
BUTANO_DIR  	?=  ../../butano
LIBBUTANO   	:=  $(BUTANO_DIR)/butano
PYTHON      	:=  python3
SOURCES     	:=  src
INCLUDES    	:=  include $(BUTANO_DIR)/common/include
DATA        	:=
GRAPHICS    	:=  graphics $(BUTANO_DIR)/common/graphics
AUDIO       	:=  audio
AUDIOBACKEND	:=  maxmod
AUDIOTOOL   	:=
DMGAUDIO    	:=  dmg_audio
DMGAUDIOBACKEND	:=  default
ROMTITLE    	:=  ATLANTIS
ROMCODE     	:=  AHCE
USERFLAGS   	:=
USERCXXFLAGS	:=
USERASFLAGS 	:=
USERLDFLAGS 	:=
USERLIBDIRS 	:=
USERLIBS    	:=
DEFAULTLIBS 	:=
STACKTRACE  	:=
USERBUILD   	:=
EXTTOOL     	:=

ifndef LIBBUTANOABS
	export LIBBUTANOABS	:=	$(realpath $(LIBBUTANO))
endif

include $(LIBBUTANOABS)/butano.mak
