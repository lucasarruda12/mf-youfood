Normalised(
THEORY MagicNumberX IS
  MagicNumber(Machine(Top))==(3.5)
END
&
THEORY UpperLevelX IS
  First_Level(Machine(Top))==(Machine(Top));
  Level(Machine(Top))==(0)
END
&
THEORY LoadedStructureX IS
  Machine(Top)
END
&
THEORY ListSeesX IS
  List_Sees(Machine(Top))==(Context,Error)
END
&
THEORY ListUsesX IS
  List_Uses(Machine(Top))==(?)
END
&
THEORY ListIncludesX IS
  Inherited_List_Includes(Machine(Top))==(?);
  List_Includes(Machine(Top))==(?)
END
&
THEORY ListPromotesX IS
  List_Promotes(Machine(Top))==(?)
END
&
THEORY ListExtendsX IS
  List_Extends(Machine(Top))==(?)
END
&
THEORY ListVariablesX IS
  External_Context_List_Variables(Machine(Top))==(?);
  Context_List_Variables(Machine(Top))==(?);
  Abstract_List_Variables(Machine(Top))==(?);
  Local_List_Variables(Machine(Top))==(?);
  List_Variables(Machine(Top))==(?);
  External_List_Variables(Machine(Top))==(?)
END
&
THEORY ListVisibleVariablesX IS
  Inherited_List_VisibleVariables(Machine(Top))==(?);
  Abstract_List_VisibleVariables(Machine(Top))==(?);
  External_List_VisibleVariables(Machine(Top))==(?);
  Expanded_List_VisibleVariables(Machine(Top))==(?);
  List_VisibleVariables(Machine(Top))==(?);
  Internal_List_VisibleVariables(Machine(Top))==(?)
END
&
THEORY ListInvariantX IS
  Gluing_Seen_List_Invariant(Machine(Top))==(btrue);
  Gluing_List_Invariant(Machine(Top))==(btrue);
  Expanded_List_Invariant(Machine(Top))==(btrue);
  Abstract_List_Invariant(Machine(Top))==(btrue);
  Context_List_Invariant(Machine(Top))==(btrue);
  List_Invariant(Machine(Top))==(btrue)
END
&
THEORY ListAssertionsX IS
  Expanded_List_Assertions(Machine(Top))==(btrue);
  Abstract_List_Assertions(Machine(Top))==(btrue);
  Context_List_Assertions(Machine(Top))==(btrue);
  List_Assertions(Machine(Top))==(btrue)
END
&
THEORY ListCoverageX IS
  List_Coverage(Machine(Top))==(btrue)
END
&
THEORY ListExclusivityX IS
  List_Exclusivity(Machine(Top))==(btrue)
END
&
THEORY ListInitialisationX IS
  Expanded_List_Initialisation(Machine(Top))==(skip);
  Context_List_Initialisation(Machine(Top))==(skip);
  List_Initialisation(Machine(Top))==(skip)
END
&
THEORY ListParametersX IS
  List_Parameters(Machine(Top))==(?)
END
&
THEORY ListInstanciatedParametersX IS
  List_Instanciated_Parameters(Machine(Top),Machine(Context))==(?);
  List_Instanciated_Parameters(Machine(Top),Machine(Error))==(?)
END
&
THEORY ListConstraintsX IS
  List_Context_Constraints(Machine(Top))==(btrue);
  List_Constraints(Machine(Top))==(btrue)
END
&
THEORY ListOperationsX IS
  Internal_List_Operations(Machine(Top))==(make_request,ready_order,assign_order,send_driver,deliver_order,driver_return);
  List_Operations(Machine(Top))==(make_request,ready_order,assign_order,send_driver,deliver_order,driver_return)
END
&
THEORY ListInputX IS
  List_Input(Machine(Top),make_request)==(pps,aa,uu);
  List_Input(Machine(Top),ready_order)==(ii);
  List_Input(Machine(Top),assign_order)==(ii,dd);
  List_Input(Machine(Top),send_driver)==(dd);
  List_Input(Machine(Top),deliver_order)==(ii,dd);
  List_Input(Machine(Top),driver_return)==(dd)
END
&
THEORY ListOutputX IS
  List_Output(Machine(Top),make_request)==(ee);
  List_Output(Machine(Top),ready_order)==(ee);
  List_Output(Machine(Top),assign_order)==(ee);
  List_Output(Machine(Top),send_driver)==(ee);
  List_Output(Machine(Top),deliver_order)==(ee);
  List_Output(Machine(Top),driver_return)==(ee)
END
&
THEORY ListHeaderX IS
  List_Header(Machine(Top),make_request)==(ee <-- make_request(pps,aa,uu));
  List_Header(Machine(Top),ready_order)==(ee <-- ready_order(ii));
  List_Header(Machine(Top),assign_order)==(ee <-- assign_order(ii,dd));
  List_Header(Machine(Top),send_driver)==(ee <-- send_driver(dd));
  List_Header(Machine(Top),deliver_order)==(ee <-- deliver_order(ii,dd));
  List_Header(Machine(Top),driver_return)==(ee <-- driver_return(dd))
END
&
THEORY ListOperationGuardX END
&
THEORY ListPreconditionX IS
  List_Precondition(Machine(Top),make_request)==(pps: PRODUCTS & aa: ADRESS & uu: USER);
  List_Precondition(Machine(Top),ready_order)==(ii: NAT);
  List_Precondition(Machine(Top),assign_order)==(ii: NAT & dd: NAT);
  List_Precondition(Machine(Top),send_driver)==(dd: NAT);
  List_Precondition(Machine(Top),deliver_order)==(ii: NAT & dd: NAT);
  List_Precondition(Machine(Top),driver_return)==(dd: NAT)
END
&
THEORY ListSubstitutionX IS
  Expanded_List_Substitution(Machine(Top),driver_return)==(dd: NAT | ee:=NotImplemented);
  Expanded_List_Substitution(Machine(Top),deliver_order)==(ii: NAT & dd: NAT | ee:=NotImplemented);
  Expanded_List_Substitution(Machine(Top),send_driver)==(dd: NAT | ee:=NotImplemented);
  Expanded_List_Substitution(Machine(Top),assign_order)==(ii: NAT & dd: NAT | ee:=NotImplemented);
  Expanded_List_Substitution(Machine(Top),ready_order)==(ii: NAT | ee:=NotImplemented);
  Expanded_List_Substitution(Machine(Top),make_request)==(pps: PRODUCTS & aa: ADRESS & uu: USER | ee:=NotImplemented);
  List_Substitution(Machine(Top),make_request)==(ee:=NotImplemented);
  List_Substitution(Machine(Top),ready_order)==(ee:=NotImplemented);
  List_Substitution(Machine(Top),assign_order)==(ee:=NotImplemented);
  List_Substitution(Machine(Top),send_driver)==(ee:=NotImplemented);
  List_Substitution(Machine(Top),deliver_order)==(ee:=NotImplemented);
  List_Substitution(Machine(Top),driver_return)==(ee:=NotImplemented)
END
&
THEORY ListConstantsX IS
  List_Valuable_Constants(Machine(Top))==(?);
  Inherited_List_Constants(Machine(Top))==(?);
  List_Constants(Machine(Top))==(?)
END
&
THEORY ListSetsX IS
  Set_Definition(Machine(Top),ERROR)==({NotImplemented,OK});
  Context_List_Enumerated(Machine(Top))==(ERROR);
  Context_List_Defered(Machine(Top))==(PRODUCTS,ADRESS,USER,ORDER_STATE);
  Context_List_Sets(Machine(Top))==(PRODUCTS,ADRESS,USER,ORDER_STATE,ERROR);
  List_Valuable_Sets(Machine(Top))==(?);
  Inherited_List_Enumerated(Machine(Top))==(?);
  Inherited_List_Defered(Machine(Top))==(?);
  Inherited_List_Sets(Machine(Top))==(?);
  List_Enumerated(Machine(Top))==(?);
  List_Defered(Machine(Top))==(?);
  List_Sets(Machine(Top))==(?)
END
&
THEORY ListHiddenConstantsX IS
  Abstract_List_HiddenConstants(Machine(Top))==(?);
  Expanded_List_HiddenConstants(Machine(Top))==(?);
  List_HiddenConstants(Machine(Top))==(?);
  External_List_HiddenConstants(Machine(Top))==(?)
END
&
THEORY ListPropertiesX IS
  Abstract_List_Properties(Machine(Top))==(btrue);
  Context_List_Properties(Machine(Top))==(PRODUCTS: FIN(INTEGER) & not(PRODUCTS = {}) & ADRESS: FIN(INTEGER) & not(ADRESS = {}) & USER: FIN(INTEGER) & not(USER = {}) & ORDER_STATE: FIN(INTEGER) & not(ORDER_STATE = {}) & ERROR: FIN(INTEGER) & not(ERROR = {}));
  Inherited_List_Properties(Machine(Top))==(btrue);
  List_Properties(Machine(Top))==(btrue)
END
&
THEORY ListSeenInfoX IS
  Seen_Internal_List_Operations(Machine(Top),Machine(Error))==(?);
  Seen_Context_List_Enumerated(Machine(Top))==(?);
  Seen_Context_List_Invariant(Machine(Top))==(btrue);
  Seen_Context_List_Assertions(Machine(Top))==(btrue);
  Seen_Context_List_Properties(Machine(Top))==(QUEUE_SIZE: NAT & pp0: PRODUCT & QUEUE_SIZE>=1 & PRODUCT: FIN(INTEGER) & not(PRODUCT = {}));
  Seen_List_Constraints(Machine(Top))==(btrue);
  Seen_List_Operations(Machine(Top),Machine(Error))==(?);
  Seen_Expanded_List_Invariant(Machine(Top),Machine(Error))==(btrue);
  Seen_Internal_List_Operations(Machine(Top),Machine(Context))==(?);
  Seen_List_Operations(Machine(Top),Machine(Context))==(?);
  Seen_Expanded_List_Invariant(Machine(Top),Machine(Context))==(btrue)
END
&
THEORY ListANYVarX IS
  List_ANY_Var(Machine(Top),make_request)==(?);
  List_ANY_Var(Machine(Top),ready_order)==(?);
  List_ANY_Var(Machine(Top),assign_order)==(?);
  List_ANY_Var(Machine(Top),send_driver)==(?);
  List_ANY_Var(Machine(Top),deliver_order)==(?);
  List_ANY_Var(Machine(Top),driver_return)==(?)
END
&
THEORY ListOfIdsX IS
  List_Of_Ids(Machine(Top)) == (? | ? | ? | ? | make_request,ready_order,assign_order,send_driver,deliver_order,driver_return | ? | seen(Machine(Context)),seen(Machine(Error)) | ? | Top);
  List_Of_HiddenCst_Ids(Machine(Top)) == (? | ?);
  List_Of_VisibleCst_Ids(Machine(Top)) == (?);
  List_Of_VisibleVar_Ids(Machine(Top)) == (? | ?);
  List_Of_Ids_SeenBNU(Machine(Top)) == (?: ?);
  List_Of_Ids(Machine(Error)) == (ERROR,NotImplemented,OK | ? | ? | ? | ? | ? | ? | ? | Error);
  List_Of_HiddenCst_Ids(Machine(Error)) == (? | ?);
  List_Of_VisibleCst_Ids(Machine(Error)) == (?);
  List_Of_VisibleVar_Ids(Machine(Error)) == (? | ?);
  List_Of_Ids_SeenBNU(Machine(Error)) == (?: ?);
  List_Of_Ids(Machine(Context)) == (PRODUCTS,ADRESS,USER,ORDER_STATE | ? | ? | ? | ? | ? | seen(Machine(Queue_ctx)) | ? | Context);
  List_Of_HiddenCst_Ids(Machine(Context)) == (? | ?);
  List_Of_VisibleCst_Ids(Machine(Context)) == (?);
  List_Of_VisibleVar_Ids(Machine(Context)) == (? | ?);
  List_Of_Ids_SeenBNU(Machine(Context)) == (?: ?);
  List_Of_Ids(Machine(Queue_ctx)) == (QUEUE_SIZE,pp0,PRODUCT | ? | ? | ? | ? | ? | ? | ? | Queue_ctx);
  List_Of_HiddenCst_Ids(Machine(Queue_ctx)) == (? | ?);
  List_Of_VisibleCst_Ids(Machine(Queue_ctx)) == (QUEUE_SIZE,pp0);
  List_Of_VisibleVar_Ids(Machine(Queue_ctx)) == (? | ?);
  List_Of_Ids_SeenBNU(Machine(Queue_ctx)) == (?: ?)
END
&
THEORY OperationsEnvX IS
  Operations(Machine(Top)) == (Type(driver_return) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?));Type(deliver_order) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?)*btype(INTEGER,?,?));Type(send_driver) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?));Type(assign_order) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?)*btype(INTEGER,?,?));Type(ready_order) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?));Type(make_request) == Cst(etype(ERROR,?,?),atype(PRODUCTS,?,?)*atype(ADRESS,?,?)*atype(USER,?,?)));
  Observers(Machine(Top)) == (Type(driver_return) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?));Type(deliver_order) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?)*btype(INTEGER,?,?));Type(send_driver) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?));Type(assign_order) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?)*btype(INTEGER,?,?));Type(ready_order) == Cst(etype(ERROR,?,?),btype(INTEGER,?,?));Type(make_request) == Cst(etype(ERROR,?,?),atype(PRODUCTS,?,?)*atype(ADRESS,?,?)*atype(USER,?,?)))
END
&
THEORY TCIntRdX IS
  predB0 == OK;
  extended_sees == KO;
  B0check_tab == KO;
  local_op == OK;
  abstract_constants_visible_in_values == KO;
  project_type == SOFTWARE_TYPE;
  event_b_deadlockfreeness == KO;
  variant_clause_mandatory == KO;
  event_b_coverage == KO;
  event_b_exclusivity == KO;
  genFeasibilityPO == KO
END
)
