/*
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#include <stdlib.h>
#include <string.h>
#include "semantics.h"
#include "error.h"

extern SymTab *symtab;
extern Token *currentToken;

Object *lookupObject(char *name)
{
  if (name == NULL)
    return NULL;

  Scope *scope = symtab->currentScope;

  while (scope != NULL)
  {
    Object *obj = findObject(scope->objList, name);
    if (obj != NULL)
    {
      return obj;
    }
    scope = scope->outer;
  }

  Object *globalObj = findObject(symtab->globalObjectList, name);
  if (globalObj != NULL)
  {
    return globalObj;
  }

  if (symtab->program != NULL && symtab->program->progAttrs != NULL)
  {
    Object *progObj = findObject(symtab->program->progAttrs->scope->objList, name);
    if (progObj != NULL)
    {
      return progObj;
    }
  }

  return NULL;
}

void checkFreshIdent(char *name)
{
  if (name == NULL)
    return;
  Object *obj = lookupObject(name);
  if (obj != NULL)
  {
    Scope *scope = symtab->currentScope;
    while (scope != NULL)
    {
      if (findObject(scope->objList, name) != NULL)
      {
        int line = currentToken ? currentToken->lineNo : 0;
        int col = currentToken ? currentToken->colNo : 0;
        error(ERR_DUPLICATE_IDENT, line, col);
        return;
      }
      scope = scope->outer;
    }
  }
}

Object *checkDeclaredIdent(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_IDENT, line, col);
    return NULL;
  }
  return obj;
}

Object *checkDeclaredConstant(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_CONSTANT, line, col);
    return NULL;
  }
  if (obj->kind != OBJ_CONSTANT)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_INVALID_CONSTANT, line, col);
    return NULL;
  }
  return obj;
}

Object *checkDeclaredType(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_TYPE, line, col);
    return NULL;
  }
  if (obj->kind != OBJ_TYPE)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_INVALID_TYPE, line, col);
    return NULL;
  }
  return obj;
}

Object *checkDeclaredVariable(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_VARIABLE, line, col);
    return NULL;
  }
  if (obj->kind != OBJ_VARIABLE)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_INVALID_VARIABLE, line, col);
    return NULL;
  }
  return obj;
}

Object *checkDeclaredFunction(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_FUNCTION, line, col);
    return NULL;
  }
  if (obj->kind != OBJ_FUNCTION)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_INVALID_FUNCTION, line, col);
    return NULL;
  }
  return obj;
}

Object *checkDeclaredProcedure(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_PROCEDURE, line, col);
    return NULL;
  }
  if (obj->kind != OBJ_PROCEDURE)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_INVALID_PROCEDURE, line, col);
    return NULL;
  }
  return obj;
}

Object *checkDeclaredLValueIdent(char *name)
{
  if (name == NULL)
    return NULL;

  Object *obj = lookupObject(name);
  if (obj == NULL)
  {
    int line = currentToken ? currentToken->lineNo : 0;
    int col = currentToken ? currentToken->colNo : 0;
    error(ERR_UNDECLARED_IDENT, line, col);
    return NULL;
  }

  switch (obj->kind)
  {
  case OBJ_VARIABLE:
    return obj;

  case OBJ_FUNCTION:
    if (symtab->currentScope != NULL &&
        symtab->currentScope->owner == obj)
    {
      return obj;
    }
    break;

  case OBJ_PARAMETER:
    if (obj->paramAttrs != NULL &&
        obj->paramAttrs->kind == PARAM_REFERENCE)
    {
      return obj;
    }
    break;
  default:
    break;
  }

  int line = currentToken ? currentToken->lineNo : 0;
  int col = currentToken ? currentToken->colNo : 0;
  error(ERR_INVALID_LVALUE, line, col);
  return NULL;
}