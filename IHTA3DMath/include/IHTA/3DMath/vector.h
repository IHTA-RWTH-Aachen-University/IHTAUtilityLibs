/**
 * \file vector.h
 * \brief Header for the 3D vector class.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2021-2023 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef INCLUDE_WATCHER_IHTA_VECTOR
#define INCLUDE_WATCHER_IHTA_VECTOR

#include <IHTA_3d_math_export.h>

///
/// \brief Namespace containing all classes and methods belonging to the IHTA 3D math library.
/// \note Namespaces cannot start with a number, thus prefixed with \p N for namespace.
///
namespace IHTA::N3DMath
{
	///
	/// \brief IHTA Vector class.
	///
	/// \todo detail description
	///
	class IHTA3DMATH_EXPORT Vector
	{	
	public:
	
	class __TBB_InitOnce;
	class _count;
	class OPENMESHDLLEXPORT;
	class _printElement;
	class _RE_MatchObject;
	class no_assign;
	struct partition_type_base;
	struct dynamic_grainsize_mode;
	class aggregated_operation;
	class aggregating_functor;
	class aggregator_generic; 
	class aligned_space;
	class ITA_BASE_API;
	class ITA_CTC_API;
	class ITA_DATA_SOURCE_API;
	class AbstractFakeit;
	class Orphanable;
	class Arena;
	class ContextHolder;
	class SPDLOG_API;
	class PROTOBUF_EXPORT;
	class GrpcLibraryCodegen;
	class noncopyable;
// namespace Eigen
	//-------AngleAxis.h--> namespace symbolic
	class BaseExpr;
	class ValueExpr;    
    //----stllterators.h
	class indexed_based_stl_iterator_base;
	class indexed_based_stl_reverse_iterator_base;
	//-----indexview.h
	   class IndexedViewImpl;
	//------Eigensolver.h
	class EigenSolver;
	//-----
	   class JacobiRotation;
	   class gebp_traits;
	   class gemm_blocking_space;
	   class gemv_traits;
	   class GeneralizedEigenSolver;
	   class SelfAdjointEigenSolver;
	   class generic_dense_assignment_kernel;
	   class indexed_based_stl_iterator_base;


//????
	class aligned_allocator;
	class AllLargeBlocksList;
	class AllLocalCaches;
	class aggregating_functor;
//namespace Catch --> namespace Matchers 
	class MatcherUntypedBase;       
	//
	class AllocatedRepeatedPtrFieldBackInsertIterator;
	class AllocationTransaction;
	class AllocControlledMode;
	class control_storage;
	class AlphaNum;
// namespace grpc_core
	//-----matchers.h
	class AuthorizationMatcher;
	// -->namespace metadata_detail
	//------metadata_batch.h
	    class AppendHelper;
	//-------promise_based_filter.h
	    class ChannelFilter;
	//---------idle_filter_state.h
	    class IdleFilterState;
	//-----promise.h
	    class Immediate;
	//------json.h
	    class Json;
	//------json_args.h
	    class JsonArgs;
	//------grpc_ares_ev_driver.h
	    class GrpcPolledFd;
	    class GrpcPolledFdFactory;
	//------grpc_ares_ev_driver_windows.cc
	    class GrpcPolledFdWindows;
	//----channel_filter.h
	    class ChannelFilter;
	//-----cpp_impl_of.h
	    class CppImplOf;
	    class CallCombinerClosureList;
	    class CallCountingHelper;
	//-------call_Finalization.h
	    class CallFinalization;
	//
//namespace Dsp
	class LayoutBase;
	class Layout;
	//
//namespace Catch
	//------catch_console_colour.hpp
	   struct Colour;
	   class ColourImpl;
	//------catch_approx.h
	   class Approx;
	//----catch_interfaces_reporter.hpp
	   class IEventListener;
	//-----catch_interface_exception.hpp
	   class IExceptionTranslator;
	   class IExceptionTranslatorRegistry;
    //-----catch_interfaces_generatortracker.hpp
	   class GeneratorUntypedBase;
	   class IGeneratorTracker;
	//-------catch_contex.h
	   class IContext;
	//------catch_interface_enum_values.hpp
	   class IMutableEnumValuesRegistry;
	//------catch_interfaces_registry_hub.hpp
	   class IMutableRegistryHub;
	//------catch_interfaces_tag_alias_registry.hpp
	   class ITagAliasRegistry;
	//------catch_interfaces_testcase.hpp
	   class ITestCaseRegistry;
	//-----catch_test_case_tracker.hpp
	   class ITestInvoker;
	//------catch_decomposer.hpp
	   class ITransientExpression;
	   class GeneratorWrapper;
	//-----xds_bootstrap.h
	   class XdsCertificateProviderPluginMapInterface;
	//------
	   class Capturer;
	//
	class ZoneInfoSource;
	class AnyInvocable;
	class ApplicationCallbackExecCtx;
// namespace CLI
	class App;
	class Option_group;
	//
	class PROFILER_API;

	class ECHServerConfig;
	class SSLKeyShare;
	class EASY_FINAL;
	class EasyProfilerExporter;
	class Regexp;
	class EndpointConfig;
	class task_traits;
	class CWorkerBase;
	class Call;
	class cache_aligned_allocator;
	class CacheBinFunctor;
	class CAdaptiveSolver;
	class MethodHandler;
	class CallbackGenericService;
	class CallData;
	class CallMetricRecorder;
	class CallOpGenericRecvMessage;
	class CallOpRecvInitialMetadata;
	class CallOpRecvMessage;
	class CallOpSendInitialMetadata;
	class CallOpSendMessage;
	class CallOpServerSendStatus;
	class CallNoOp;
	class CallOnceInitializedMutex;
	class CallOpClientRecvStatus;
	class CallOpClientSendClose;
	class CompletionQueueTag;
	class CallPushPull;
	class CallTracer;
	class Regexp;


	class ABSL_DLL;
	class GeneratorFactory;
	class ServerContextBase;
	class GenericCirculator_CenterEntityFnsT;
	class GenericCirculator_ValueHandleFnsT_DEPRECATED;
	class GenericCirculator_DereferenciabilityCheckT;
	class GenericCirculator_ValueHandleFnsT;
	class GenericCirculator_ValueHandleFnsT;
	class GenericCirculatorBaseT;
	class GenericIteratorT;
	class GenericTypeHandler;
	class get_locale;
	class GetDeallocator;
	class GenericTypeHandler;
	class GetStringValueHelper;
	class GlobalConfigEnv;
	class BlockI;
	class global_control;
	class ResolverFactory;
	class governor;
	class GraphCycles;
	class GrowableArray;
	class GrpcLibraryInterface;
	class GrpcLibraryCodegen;
	class GrpcAresQuery;
	class LoadBalancingPolicyFactory;
	class GrpcLibraryInitializer;
	class GrpcLibraryInterface;
	class MemoryAllocatorImpl;




	class IContext;
	class ITA_SIMULATION_SCHEDULER_API;
	class ITA_GEO_API;
	class ITA_PROPAGATION_PATH_SIM_API;
	class ImmutableFieldGenerator;
	class IITASampleInterpolationRoutine;
	class ImmutableFieldLiteGenerator;
	class ExtensionGenerator;
	class MessageGenerator;
	class ServiceGenerator;
	class Impl;
	class PROTOC_EXPORT;
	class ImplicitWeakTypeHandler;
	class IndentScope;
	class IniFileReader;
	class IniFileWriter;
	class ITACriticalSectionImpl;
	class ITA_BASE_API;
	class ITA_DATA_SOURCES_API;
	class ITA_CONVOLUTION_API;
	class ITA_FFT_API;
	class ITALogDataBase;
	class ITAFFTBackend;
	class ITAFFTRealization;
	class ITASoundSample;
	class ITA_SAMPLER_API;
	class ITA_CTC_API;
	class ITASoundSamplerSlotbuffer;
	class ITAStreamInfo;
	class ITASoundSamplerImpl;
	class ITASoundSamplerPlayback;
	class ITASoundSamplerSlot;
	class ITATimeseriesAnalyzer;
	class ITAUPTriggerWatch;
	class iter_impl;
	class iterator_buffer;
	class iterator_input_adapter;
	class IteratorValueAdapter;
	class iteration_proxy_value;
	class buffer;
	class IVAAudioDriverBackend;
	class IVAAudioRendererFactory;
	class IVAAudioReproduction;
	class IVAAudioReproductionFactory;
	class IVAAudioSignalSource;
	class VABASE_API;
	class IVAMotionModel;
	class VANET_API;
	class IVABinauralWaveFront;
	class IVADirectivity;
	class VACORE_API;
	class IVASpatialEncoding;
	class IVistaCreator;


	class JsonEscaping;
	class JsonReader;
	class JsonWriter;
	class JumpTable;
	class json_pointer;
	class json_ref;
	class json_sax_acceptor;
	class json_sax_dom_callback_parser;
	class json_sax_dom_parser;
	class KernelTimeout;





	class VISTAINTERPROCCOMMAPI;
	class VISTABASEAPI;
	class VISTAASPECTSAPI;
	class VISTATOOLSAPI;
	class VISTAMATHAPI;
	class IVistaCreator;
	class VistaGenericCreatorGenerator;
	class VistaGenericFactory;
	class VistaMatrix;
	class VistaVector;
	class VistaPolynomial;
	class VISTA_DEPRECATED;
	class VistaProtocolMeasure;
	class VTUtils;
	};
} // namespace IHTA::N3DMath

#endif
