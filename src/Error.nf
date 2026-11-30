Normalised(
THEORY MagicNumberX IS
  MagicNumber(Machine(Error))==(3.5)
END
&
THEORY UpperLevelX IS
  First_Level(Machine(Error))==(Machine(Error));
  Level(Machine(Error))==(0)
END
&
THEORY LoadedStructureX IS
  Machine(Error)
END
&
THEORY ListSeesX IS
  List_Sees(Machine(Error))==(?)
END
&
THEORY ListUsesX IS
  List_Uses(Machine(Error))==(?)
END
&
THEORY ListIncludesX IS
  Inherited_List_Includes(Machine(Error))==(?);
  List_Includes(Machine(Error))==(?)
END
&
THEORY ListPromotesX IS
  List_Promotes(Machine(Error))==(?)
END
&
THEORY ListExtendsX IS
  List_Extends(Machine(Error))==(?)
END
&
THEORY ListVariablesX IS
  External_Context_List_Variables(Machine(Error))==(?);
  Context_List_Variables(Machine(Error))==(?);
  Abstract_List_Variables(Machine(Error))==(?);
  Local_List_Variables(Machine(Error))==(?);
  List_Variables(Machine(Error))==(?);
  External_List_Variables(Machine(Error))==(?)
END
&
THEORY ListVisibleVariablesX IS
  Inherited_List_VisibleVariables(Machine(Error))==(?);
  Abstract_List_VisibleVariables(Machine(Error))==(?);
  External_List_VisibleVariables(Machine(Error))==(?);
  Expanded_List_VisibleVariables(Machine(Error))==(?);
  List_VisibleVariables(Machine(Error))==(?);
  Internal_List_VisibleVariables(Machine(Error))==(?)
END
&
THEORY ListInvariantX IS
  Gluing_Seen_List_Invariant(Machine(Error))==(btrue);
  Gluing_List_Invariant(Machine(Error))==(btrue);
  Expanded_List_Invariant(Machine(Error))==(btrue);
  Abstract_List_Invariant(Machine(Error))==(btrue);
  Context_List_Invariant(Machine(Error))==(btrue);
  List_Invariant(Machine(Error))==(btrue)
END
&
THEORY ListAssertionsX IS
  Expanded_List_Assertions(Machine(Error))==(btrue);
  Abstract_List_Assertions(Machine(Error))==(btrue);
  Context_List_Assertions(Machine(Error))==(btrue);
  List_Assertions(Machine(Error))==(btrue)
END
&
THEORY ListCoverageX IS
  List_Coverage(Machine(Error))==(btrue)
END
&
THEORY ListExclusivityX IS
  List_Exclusivity(Machine(Error))==(btrue)
END
&
THEORY ListInitialisationX IS
  Expanded_List_Initialisation(Machine(Error))==(skip);
  Context_List_Initialisation(Machine(Error))==(skip);
  List_Initialisation(Machine(Error))==(skip)
END
&
THEORY ListParametersX IS
  List_Parameters(Machine(Error))==(?)
END
&
THEORY ListInstanciatedParametersX END
&
THEORY ListConstraintsX IS
  List_Context_Constraints(Machine(Error))==(btrue);
  List_Constraints(Machine(Error))==(btrue)
END
&
THEORY ListOperationsX IS
  Internal_List_Operations(Machine(Error))==(?);
  List_Operations(Machine(Error))==(?)
END
&
THEORY ListInputX END
&
THEORY ListOutputX END
&
THEORY ListHeaderX END
&
THEORY ListOperationGuardX END
&
THEORY ListPreconditionX END
&
THEORY ListSubstitutionX END
&
THEORY ListConstantsX IS
  List_Valuable_Constants(Machine(Error))==(?);
  Inherited_List_Constants(Machine(Error))==(?);
  List_Constants(Machine(Error))==(?)
END
&
THEORY ListSetsX IS
  Set_Definition(Machine(Error),ERROR)==({NotImplemented,OK});
  Context_List_Enumerated(Machine(Error))==(?);
  Context_List_Defered(Machine(Error))==(?);
  Context_List_Sets(Machine(Error))==(?);
  List_Valuable_Sets(Machine(Error))==(?);
  Inherited_List_Enumerated(Machine(Error))==(?);
  Inherited_List_Defered(Machine(Error))==(?);
  Inherited_List_Sets(Machine(Error))==(?);
  List_Enumerated(Machine(Error))==(ERROR);
  List_Defered(Machine(Error))==(?);
  List_Sets(Machine(Error))==(ERROR)
END
&
THEORY ListHiddenConstantsX IS
  Abstract_List_HiddenConstants(Machine(Error))==(?);
  Expanded_List_HiddenConstants(Machine(Error))==(?);
  List_HiddenConstants(Machine(Error))==(?);
  External_List_HiddenConstants(Machine(Error))==(?)
END
&
THEORY ListPropertiesX IS
  Abstract_List_Properties(Machine(Error))==(btrue);
  Context_List_Properties(Machine(Error))==(btrue);
  Inherited_List_Properties(Machine(Error))==(btrue);
  List_Properties(Machine(Error))==(ERROR: FIN(INTEGER) & not(ERROR = {}))
END
&
THEORY ListSeenInfoX END
&
THEORY ListANYVarX END
&
THEORY ListOfIdsX IS
  List_Of_Ids(Machine(Error)) == (ERROR,NotImplemented,OK | ? | ? | ? | ? | ? | ? | ? | Error);
  List_Of_HiddenCst_Ids(Machine(Error)) == (? | ?);
  List_Of_VisibleCst_Ids(Machine(Error)) == (?);
  List_Of_VisibleVar_Ids(Machine(Error)) == (? | ?);
  List_Of_Ids_SeenBNU(Machine(Error)) == (?: ?)
END
&
THEORY SetsEnvX IS
  Sets(Machine(Error)) == (Type(ERROR) == Cst(SetOf(etype(ERROR,0,1))))
END
&
THEORY ConstantsEnvX IS
  Constants(Machine(Error)) == (Type(NotImplemented) == Cst(etype(ERROR,0,1));Type(OK) == Cst(etype(ERROR,0,1)))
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
