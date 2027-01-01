// Code written by Fom477
// Copyright Fom477 2026

#ifndef FORMIT_TEMPLATE
#define FORMIT_TEMPLATE 1

/**
 * Template structure:
 * /-
 * | --- Miscellaneous files
 * | config.json // Default configs
 * | dependencies.json // Required dependencies
 * | ide.json // IDE
 * | license.txt // License file
 * | template.json // Announcing template
 * -/
*/

#include <remote/download.h>

typedef struct TemplateConfig  TemplateConfig;
typedef struct TemplateEditor  TemplateEditor;
typedef struct TemplateLicense TemplateLicense;
typedef struct Template        Template;

struct TemplateConfig
{
    const char *Language;


};

struct TemplateEditor
{
    const char    *CommandLine; // Fmt
    DownloadSource Source;
};

struct TemplateLicense
{
    const char *Name;
    const char *License; // Full license quote
};

struct Template
{

};

#ifdef __cplusplus
extern "C"
{
#endif



#ifdef __cplusplus
}
#endif

#endif