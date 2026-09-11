//////////////////////////////////////////////////////////////////////
// This file is part of Remere's Map Editor
//////////////////////////////////////////////////////////////////////
// Remere's Map Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// Remere's Map Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//////////////////////////////////////////////////////////////////////

#ifndef RME_DEFINITIONS_H_
#define RME_DEFINITIONS_H_

// Short product name (window title, welcome, status, map metadata)
#define __RME_APPLICATION_NAME__ "RME"
#define __W_RME_APPLICATION_NAME__ wxString(__RME_APPLICATION_NAME__)
// Formal product name (About, local data folder references)
#define __RME_APPLICATION_FULL_NAME__ "Remere's Map Editor"
#define __W_RME_APPLICATION_FULL_NAME__ wxString(__RME_APPLICATION_FULL_NAME__)
// Windows registry / wxConfig application + vendor (clean break from Canary Map Editor / OpenTibiaBR)
#define __RME_CONFIG_APP_NAME__ "RME"
#define __RME_CONFIG_VENDOR__ "Remere"

// Version info
// xxyyzzt (major, minor, subversion)
#define __RME_VERSION_MAJOR__ 4
#define __RME_VERSION_MINOR__ 0
#define __RME_SUBVERSION__ 0

#define __LIVE_NET_VERSION__ 5

#define MAKE_VERSION_ID(major, minor, subversion) \
	((major) * 10000000 + (minor) * 100000 + (subversion) * 1000)

#define __RME_VERSION_ID__ MAKE_VERSION_ID( \
	__RME_VERSION_MAJOR__,                  \
	__RME_VERSION_MINOR__,                  \
	__RME_SUBVERSION__                      \
)

#ifdef __EXPERIMENTAL__
	#define __RME_VERSION__ std::string(i2s(__RME_VERSION_MAJOR__) + "." + i2s(__RME_VERSION_MINOR__) + "." + i2s(__RME_SUBVERSION__) + " BETA")
	#define __W_RME_VERSION__ (wxString() << __RME_VERSION_MAJOR__ << "." << __RME_VERSION_MINOR__ << "." << __RME_SUBVERSION__ << " BETA")
#elif __SNAPSHOT__
	#define __RME_VERSION__ std::string(i2s(__RME_VERSION_MAJOR__) + "." + i2s(__RME_VERSION_MINOR__) + "." + i2s(__RME_SUBVERSION__) + " - SNAPSHOT")
	#define __W_RME_VERSION__ (wxString() << __RME_VERSION_MAJOR__ << "." << __RME_VERSION_MINOR__ << "." << __RME_SUBVERSION__ << " - SNAPSHOT")
#else
	#define __RME_VERSION__ std::string(i2s(__RME_VERSION_MAJOR__) + "." + i2s(__RME_VERSION_MINOR__) + "." + i2s(__RME_SUBVERSION__))
	#define __W_RME_VERSION__ (wxString() << __RME_VERSION_MAJOR__ << "." << __RME_VERSION_MINOR__ << "." << __RME_SUBVERSION__)
#endif
// OS

// Native wire id (OTB/OTC catalog / protocol 333)
#define CLIENT_VERSION 333

#ifdef __VISUALC__
	#pragma warning(disable : 4996) // Stupid MSVC complaining 'bout "unsafe" functions
	#pragma warning(disable : 4800) // Bool conversion warning
	#pragma warning(disable : 4100) // Unused parameter warning ( I like to name unused stuff... )
	#pragma warning(disable : 4706) // Assignment within conditional expression
#endif

#ifndef FORCEINLINE
	#ifdef __VISUALC__
		#define FORCEINLINE __forceinline
	#else
		#define FORCEINLINE inline
	#endif
#endif

// Debug mode?
#if defined __DEBUG__ || defined _DEBUG || defined __DEBUG_MODE__
	#undef __DEBUG_MODE__
	#define __DEBUG_MODE__ 1
	#undef _DEBUG
	#define _DEBUG 1
	#undef __DEBUG__
	#define __DEBUG__ 1
#else
	#ifndef __RELEASE__
		#define __RELEASE__ 1
	#endif
	#ifndef NDEBUG
		#define NDEBUG 1
	#endif
#endif

#ifdef __RELEASE__
	#ifdef __VISUALC__
		#define _SCL_SECURE 0
		#define _SECURE_SCL 0 // They can't even decide on a coherent define interface!
		#define _HAS_ITERATOR_DEBUGGING 0
	#endif
#endif

#ifndef _DONT_USE_PROCESS_COM
	#if defined __WINDOWS__ && !defined _USE_PROCESS_COM
		#define _USE_PROCESS_COM
	#endif
#endif

#define MAP_LOAD_FILE_WILDCARD "OpenTibia Binary Map (*.otbm)|*.otbm"
#define MAP_SAVE_FILE_WILDCARD "OpenTibia Binary Map (*.otbm)|*.otbm"

// wxString conversions
#define nstr(str) std::string((const char*)(str.mb_str(wxConvUTF8)))
#define wxstr(str) wxString((str).c_str(), wxConvUTF8)

// increment & decrement definitions
#define IMPLEMENT_INCREMENT_OP(Type)                     \
	namespace {                                          \
		Type &operator++(Type &type) {                   \
			return (type = static_cast<Type>(type + 1)); \
		}                                                \
		Type operator++(Type &type, int) {               \
			return static_cast<Type>((++type) - 1);      \
		}                                                \
	}

#define IMPLEMENT_DECREMENT_OP(Type)                     \
	namespace {                                          \
		Type &operator--(Type &type) {                   \
			return (type = static_cast<Type>(type - 1)); \
		}                                                \
		Type operator--(Type &type, int) {               \
			return static_cast<Type>((--type) + 1);      \
		}                                                \
	}

#endif
