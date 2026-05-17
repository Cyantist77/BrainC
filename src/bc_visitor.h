#ifndef _BC_VISITOR_H
#define _BC_VISITOR_H

#include "bc_node.h"
#include "bc_value.h"
#include "bc_state.h"

#define BC_SUB_MAX_DEPTH 10000

BC_Value BC_Visitor_Eval(BC_State* t_state, BC_Node* t_node);

void BC_Visitor_Visit(BC_State* t_state, BC_Node* t_node);

void BC_Visitor_VisitBlock(BC_State* t_state, BC_Node* t_node);
void BC_Visitor_VisitLoop(BC_State* t_state, BC_Node* t_node);
void BC_Visitor_VisitCall(BC_State* t_state, BC_Node* t_node);

void BC_Visitor_VisitInclude(BC_State* t_state, BC_Node* t_node);

void BC_Visitor_VisitSubDecl(BC_State* t_state, BC_Node* t_node);
void BC_Visitor_VisitTapeDecl(BC_State* t_state, BC_Node* t_node);
void BC_Visitor_VisitAliasDecl(BC_State* t_state, BC_Node* t_node);

void BC_Visitor_VisitOperation(BC_State* t_state, BC_Node* t_node);

#endif