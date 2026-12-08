// Fill out your copyright notice in the Description page of Project Settings.


#include "SetParameterByName.h"

// --- SET VARIABLE BY NAME (Scalars & Structs) ---
void USetParameterByName::SetVariableByName(const UObject* Target, FName VariableName, const int32& Value)
{
    ensure(false);
}

DEFINE_FUNCTION(USetParameterByName::execSetVariableByName)
{
    // 1. Pop 'Target' parameter from the execution stack
    Stack.MostRecentProperty = nullptr;
    Stack.MostRecentPropertyAddress = nullptr;
    Stack.StepCompiledIn(nullptr, nullptr);
    void* TargetAddress = Stack.MostRecentPropertyAddress;
    FProperty* TargetProperty = Stack.MostRecentProperty;

    // 2. Pop 'VariableName' parameter from the execution stack
    P_GET_PROPERTY(FNameProperty, VariableName);

    // 3. Pop Value (now wildcard)
    Stack.MostRecentProperty = nullptr;
    Stack.MostRecentPropertyAddress = nullptr;
    Stack.StepCompiledIn(nullptr, nullptr);
    void* ValueAddress = Stack.MostRecentPropertyAddress;
    FProperty* ValueProperty = Stack.MostRecentProperty;

    P_FINISH;

    P_NATIVE_BEGIN;
    {
        // If Target pin is left unconnected, fallback to Self (Stack.Object)
        if (!TargetAddress && Stack.Object)
        {
            UObject* ActualTarget = Stack.Object;
            if (ActualTarget && ValueProperty && ValueAddress)
            {
                FProperty* VarProperty = FindFProperty<FProperty>(ActualTarget->GetClass(), VariableName);
                if (VarProperty)
                {
                    void* VarPtr = VarProperty->ContainerPtrToValuePtr<void>(ActualTarget);

                    FArrayProperty* TargetArrayProp = CastField<FArrayProperty>(VarProperty);
                    FArrayProperty* ValueArrayProp = CastField<FArrayProperty>(ValueProperty);

                    if (TargetArrayProp && ValueArrayProp)
                    {
                        if (TargetArrayProp->Inner && ValueArrayProp->Inner && TargetArrayProp->Inner->SameType(ValueArrayProp->Inner))
                        {
                            TargetArrayProp->CopyCompleteValue(VarPtr, ValueAddress);
                        }
                    }
                    else if (VarProperty->SameType(ValueProperty))
                    {
                        VarProperty->CopyCompleteValue(VarPtr, ValueAddress);
                    }
                    else
                    {
                        // Float <-> Double conversion fallback
                        FFloatProperty* TargetFloat = CastField<FFloatProperty>(VarProperty);
                        FDoubleProperty* ValDouble = CastField<FDoubleProperty>(ValueProperty);
                        FDoubleProperty* TargetDouble = CastField<FDoubleProperty>(VarProperty);
                        FFloatProperty* ValFloat = CastField<FFloatProperty>(ValueProperty);

                        if (TargetFloat && ValDouble)
                            TargetFloat->SetPropertyValue(VarPtr, (float)ValDouble->GetPropertyValue(ValueAddress));
                        else if (TargetDouble && ValFloat)
                            TargetDouble->SetPropertyValue(VarPtr, (double)ValFloat->GetPropertyValue(ValueAddress));
                    }
                }
            }
        }
        else if (TargetProperty && TargetAddress && ValueProperty && ValueAddress)
        {
            // Case A: Target is an Object Reference
            if (FObjectProperty* ObjProp = CastField<FObjectProperty>(TargetProperty))
            {
                UObject* TargetObj = *((UObject**)TargetAddress);
                UObject* ActualTarget = TargetObj ? TargetObj : Stack.Object;

                if (ActualTarget)
                {
                    FProperty* VarProperty = FindFProperty<FProperty>(ActualTarget->GetClass(), VariableName);
                    if (VarProperty)
                    {
                        void* VarPtr = VarProperty->ContainerPtrToValuePtr<void>(ActualTarget);

                        FArrayProperty* TargetArrayProp = CastField<FArrayProperty>(VarProperty);
                        FArrayProperty* ValueArrayProp = CastField<FArrayProperty>(ValueProperty);

                        if (TargetArrayProp && ValueArrayProp)
                        {
                            if (TargetArrayProp->Inner && ValueArrayProp->Inner && TargetArrayProp->Inner->SameType(ValueArrayProp->Inner))
                            {
                                TargetArrayProp->CopyCompleteValue(VarPtr, ValueAddress);
                            }
                        }
                        else if (VarProperty->SameType(ValueProperty))
                        {
                            VarProperty->CopyCompleteValue(VarPtr, ValueAddress);
                        }
                        else
                        {
                            FFloatProperty* TargetFloat = CastField<FFloatProperty>(VarProperty);
                            FDoubleProperty* ValDouble = CastField<FDoubleProperty>(ValueProperty);
                            FDoubleProperty* TargetDouble = CastField<FDoubleProperty>(VarProperty);
                            FFloatProperty* ValFloat = CastField<FFloatProperty>(ValueProperty);

                            if (TargetFloat && ValDouble)
                                TargetFloat->SetPropertyValue(VarPtr, (float)ValDouble->GetPropertyValue(ValueAddress));
                            else if (TargetDouble && ValFloat)
                                TargetDouble->SetPropertyValue(VarPtr, (double)ValFloat->GetPropertyValue(ValueAddress));
                        }
                    }
                }
            }
            // Case B: Target is a Struct Instance (e.g. from 'Get a ref by index')
            else if (FStructProperty* StructProp = CastField<FStructProperty>(TargetProperty))
            {
                UScriptStruct* StructScriptStruct = StructProp->Struct;
                if (StructScriptStruct)
                {
                    FProperty* VarProperty = FindFProperty<FProperty>(StructScriptStruct, VariableName);
                    if (VarProperty)
                    {
                        void* VarPtr = VarProperty->ContainerPtrToValuePtr<void>(TargetAddress);

                        FArrayProperty* TargetArrayProp = CastField<FArrayProperty>(VarProperty);
                        FArrayProperty* ValueArrayProp = CastField<FArrayProperty>(ValueProperty);

                        if (TargetArrayProp && ValueArrayProp)
                        {
                            if (TargetArrayProp->Inner && ValueArrayProp->Inner && TargetArrayProp->Inner->SameType(ValueArrayProp->Inner))
                            {
                                TargetArrayProp->CopyCompleteValue(VarPtr, ValueAddress);
                            }
                        }
                        else if (VarProperty->SameType(ValueProperty))
                        {
                            VarProperty->CopyCompleteValue(VarPtr, ValueAddress);
                        }
                        else
                        {
                            FFloatProperty* TargetFloat = CastField<FFloatProperty>(VarProperty);
                            FDoubleProperty* ValDouble = CastField<FDoubleProperty>(ValueProperty);
                            FDoubleProperty* TargetDouble = CastField<FDoubleProperty>(VarProperty);
                            FFloatProperty* ValFloat = CastField<FFloatProperty>(ValueProperty);

                            if (TargetFloat && ValDouble)
                                TargetFloat->SetPropertyValue(VarPtr, (float)ValDouble->GetPropertyValue(ValueAddress));
                            else if (TargetDouble && ValFloat)
                                TargetDouble->SetPropertyValue(VarPtr, (double)ValFloat->GetPropertyValue(ValueAddress));
                        }
                    }
                }
            }
        }
    }
    P_NATIVE_END;
}

// --- GET VARIABLE BY NAME (Scalars & Structs) ---
bool USetParameterByName::GetVariableByName(const UObject* Target, FName VariableName, int32& OutValue)
{
    ensure(false);
    return false;
}

DEFINE_FUNCTION(USetParameterByName::execGetVariableByName)
{
    Stack.MostRecentProperty = nullptr;
    Stack.MostRecentPropertyAddress = nullptr;
    Stack.StepCompiledIn(nullptr, nullptr);
    void* TargetAddress = Stack.MostRecentPropertyAddress;
    FProperty* TargetProperty = Stack.MostRecentProperty;

    P_GET_PROPERTY(FNameProperty, VariableName);

    Stack.MostRecentProperty = nullptr;
    Stack.MostRecentPropertyAddress = nullptr;
    Stack.StepCompiledIn(nullptr, nullptr);
    void* OutValueAddress = Stack.MostRecentPropertyAddress;
    FProperty* OutValueProperty = Stack.MostRecentProperty;

    P_FINISH;

    bool bSuccess = false;

    P_NATIVE_BEGIN;
    {
        if (!TargetAddress && Stack.Object)
        {
            UObject* ActualTarget = Stack.Object;
            if (ActualTarget && OutValueProperty && OutValueAddress)
            {
                FProperty* VarProperty = FindFProperty<FProperty>(ActualTarget->GetClass(), VariableName);
                if (VarProperty)
                {
                    void* VarPtr = VarProperty->ContainerPtrToValuePtr<void>(ActualTarget);

                    FArrayProperty* TargetArrayProp = CastField<FArrayProperty>(VarProperty);
                    FArrayProperty* OutArrayProp = CastField<FArrayProperty>(OutValueProperty);

                    if (TargetArrayProp && OutArrayProp)
                    {
                        if (TargetArrayProp->Inner && OutArrayProp->Inner && TargetArrayProp->Inner->SameType(OutArrayProp->Inner))
                        {
                            TargetArrayProp->CopyCompleteValue(OutValueAddress, VarPtr);
                            bSuccess = true;
                        }
                    }
                    else if (VarProperty->SameType(OutValueProperty))
                    {
                        VarProperty->CopyCompleteValue(OutValueAddress, VarPtr);
                        bSuccess = true;
                    }
                    else
                    {
                        FFloatProperty* VarFloat = CastField<FFloatProperty>(VarProperty);
                        FDoubleProperty* OutDouble = CastField<FDoubleProperty>(OutValueProperty);
                        FDoubleProperty* VarDouble = CastField<FDoubleProperty>(VarProperty);
                        FFloatProperty* OutFloat = CastField<FFloatProperty>(OutValueProperty);

                        if (VarFloat && OutDouble)
                        {
                            OutDouble->SetPropertyValue(OutValueAddress, (double)VarFloat->GetPropertyValue(VarPtr));
                            bSuccess = true;
                        }
                        else if (VarDouble && OutFloat)
                        {
                            OutFloat->SetPropertyValue(OutValueAddress, (float)VarDouble->GetPropertyValue(VarPtr));
                            bSuccess = true;
                        }
                    }
                }
            }
        }
        else if (TargetProperty && TargetAddress)
        {
            if (FObjectProperty* ObjProp = CastField<FObjectProperty>(TargetProperty))
            {
                UObject* TargetObj = *((UObject**)TargetAddress);
                UObject* ActualTarget = TargetObj ? TargetObj : Stack.Object;

                if (ActualTarget)
                {
                    FProperty* VarProperty = FindFProperty<FProperty>(ActualTarget->GetClass(), VariableName);
                    if (VarProperty)
                    {
                        void* VarPtr = VarProperty->ContainerPtrToValuePtr<void>(ActualTarget);

                        FArrayProperty* TargetArrayProp = CastField<FArrayProperty>(VarProperty);
                        FArrayProperty* OutArrayProp = CastField<FArrayProperty>(OutValueProperty);

                        if (TargetArrayProp && OutArrayProp)
                        {
                            if (TargetArrayProp->Inner && OutArrayProp->Inner && TargetArrayProp->Inner->SameType(OutArrayProp->Inner))
                            {
                                TargetArrayProp->CopyCompleteValue(OutValueAddress, VarPtr);
                                bSuccess = true;
                            }
                        }
                        else if (VarProperty->SameType(OutValueProperty))
                        {
                            VarProperty->CopyCompleteValue(OutValueAddress, VarPtr);
                            bSuccess = true;
                        }
                        else
                        {
                            FFloatProperty* VarFloat = CastField<FFloatProperty>(VarProperty);
                            FDoubleProperty* OutDouble = CastField<FDoubleProperty>(OutValueProperty);
                            FDoubleProperty* VarDouble = CastField<FDoubleProperty>(VarProperty);
                            FFloatProperty* OutFloat = CastField<FFloatProperty>(OutValueProperty);

                            if (VarFloat && OutDouble)
                            {
                                OutDouble->SetPropertyValue(OutValueAddress, (double)VarFloat->GetPropertyValue(VarPtr));
                                bSuccess = true;
                            }
                            else if (VarDouble && OutFloat)
                            {
                                OutFloat->SetPropertyValue(OutValueAddress, (float)VarDouble->GetPropertyValue(VarPtr));
                                bSuccess = true;
                            }
                        }
                    }
                }
            }
            else if (FStructProperty* StructProp = CastField<FStructProperty>(TargetProperty))
            {
                UScriptStruct* StructScriptStruct = StructProp->Struct;
                if (StructScriptStruct)
                {
                    FProperty* VarProperty = FindFProperty<FProperty>(StructScriptStruct, VariableName);
                    if (VarProperty)
                    {
                        void* VarPtr = VarProperty->ContainerPtrToValuePtr<void>(TargetAddress);

                        FArrayProperty* TargetArrayProp = CastField<FArrayProperty>(VarProperty);
                        FArrayProperty* OutArrayProp = CastField<FArrayProperty>(OutValueProperty);

                        if (TargetArrayProp && OutArrayProp)
                        {
                            if (TargetArrayProp->Inner && OutArrayProp->Inner && TargetArrayProp->Inner->SameType(OutArrayProp->Inner))
                            {
                                TargetArrayProp->CopyCompleteValue(OutValueAddress, VarPtr);
                                bSuccess = true;
                            }
                        }
                        else if (VarProperty->SameType(OutValueProperty))
                        {
                            VarProperty->CopyCompleteValue(OutValueAddress, VarPtr);
                            bSuccess = true;
                        }
                        else
                        {
                            FFloatProperty* VarFloat = CastField<FFloatProperty>(VarProperty);
                            FDoubleProperty* OutDouble = CastField<FDoubleProperty>(OutValueProperty);
                            FDoubleProperty* VarDouble = CastField<FDoubleProperty>(VarProperty);
                            FFloatProperty* OutFloat = CastField<FFloatProperty>(OutValueProperty);

                            if (VarFloat && OutDouble)
                            {
                                OutDouble->SetPropertyValue(OutValueAddress, (double)VarFloat->GetPropertyValue(VarPtr));
                                bSuccess = true;
                            }
                            else if (VarDouble && OutFloat)
                            {
                                OutFloat->SetPropertyValue(OutValueAddress, (float)VarDouble->GetPropertyValue(VarPtr));
                                bSuccess = true;
                            }
                        }
                    }
                }
            }
        }
    }
    P_NATIVE_END;

    *(bool*)RESULT_PARAM = bSuccess;
}